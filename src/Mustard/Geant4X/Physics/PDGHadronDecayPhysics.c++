// -*- C++ -*-
//
// Copyright (C) 2020-2026  Shihan Zhao and contributors
//
// This file is part of Mustard, an offline software framework for HEP experiments.
//
// Mustard is free software: you can redistribute it and/or modify it under the
// terms of the GNU General Public License as published by the Free Software
// Foundation, either version 3 of the License, or (at your option) any later
// version.
//
// Mustard is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along with
// Mustard. If not, see <https://www.gnu.org/licenses/>.

#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Physics/PDGHadronDecayPhysics.h++"
#include "Mustard/Geant4X/Physics/PDGHeavyHadronDecayData.h++"
#include "Mustard/Geant4X/Physics/PDGLightHadronDecayData.h++"
#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/IO/Print.h++"

#include "G4DalitzDecayChannel.hh"
#include "G4DecayTable.hh"
#include "G4HadronicBuilder.hh"
#include "G4HadronicParameters.hh"
#include "G4KL3DecayChannel.hh"
#include "G4NeutronBetaDecayChannel.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4PhaseSpaceDecayChannel.hh"
#include "G4String.hh"
#include "G4VDecayChannel.hh"

#include "gtl/phmap.hpp"

#include "fmt/format.h"

#include <cmath>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace Mustard::Geant4X::inline Physics {

static_assert(PDGLightHadronDecayData::nStates == 76 and PDGLightHadronDecayData::nChannels == 429 and PDGLightHadronDecayData::nKeptG4States == 4,
              "PDGLightHadronDecayData counts changed; update the integrator and re-validate the smoke checks.");
static_assert(PDGHeavyHadronDecayData::nStates == 45 and PDGHeavyHadronDecayData::nChannels == 1610 and PDGHeavyHadronDecayData::nKeptG4States == 8,
              "PDGHeavyHadronDecayData counts changed; update the integrator and re-validate the smoke checks.");

PDGHadronDecayPhysics::PDGHadronDecayPhysics(int verbose) :
    G4VPhysicsConstructor{"PDGHadronDecayPhysics"},
    fLightTable{true, false, 0, {}, {}},
    fHeavyTable{true, false, 0, {}, {}},
    fMessengerRegister{this} {
    verboseLevel = verbose;
}

auto PDGHadronDecayPhysics::ConstructParticle() -> void {
    InstallIfEnabled(TableType::Light);
    InstallIfEnabled(TableType::Heavy);
}

auto PDGHadronDecayPhysics::Enable(TableType type, bool enabled) -> void {
    auto& table{Table(type)};
    table.enable = enabled;
    if (not(G4ParticleTable::GetParticleTable()->entries() > 0)) [[unlikely]] {
        // Only possible if the command runs before the physics list has been
        // constructed; the physics constructor applies the flag then.
        Mustard::MasterPrintWarning(fmt::format(
            "The {} enable flag is set to {}, but the Geant4 particle table does not exist yet; "
            "the flag will be applied during ConstructParticle.",
            ProfileName(type), enabled ? "true" : "false"));
        return;
    }
    if (enabled) {
        Install(type);
    } else {
        Restore(type);
    }
}

auto PDGHadronDecayPhysics::InstallIfEnabled(TableType type) -> void {
    const auto& table{Table(type)};
    if (table.enable) {
        Install(type);
    } else if (table.installed) {
        Restore(type);
    } else {
        Mustard::MasterPrintInfo(fmt::format(
            "The {} PDG decay tables are disabled; the replaced states keep their Geant4 default decay tables.",
            ProfileName(type)));
    }
}

auto PDGHadronDecayPhysics::Build(TableType type) -> void {
    auto& table{Table(type)};
    if (type == TableType::Heavy) {
        // Populate the Geant4 dummy tables that the heavy-flavour builder would
        // install, so the saved original tables are the actual Geant4 defaults.
        if (G4HadronicParameters::Instance()->EnableBCParticles()) {
            G4HadronicBuilder::BuildDecayTableForBCHadrons();
        }
    }

    const auto particleTable{G4ParticleTable::GetParticleTable()};
    gtl::flat_hash_map<G4ParticleDefinition*, std::unique_ptr<G4DecayTable>> generated;
    gtl::flat_hash_map<G4ParticleDefinition*, G4DecayTable*> originals;

    const auto buildDecayTable{[&](const auto& dataState) -> std::unique_ptr<G4DecayTable> {
        using ChannelClass = std::remove_cvref_t<decltype(dataState.channels[0].channelClass)>;
        auto decayTable{std::make_unique<G4DecayTable>()};
        for (int i{}; i < dataState.nChannels; ++i) {
            const auto& channelData{dataState.channels[i]};
            const auto recordID{channelData.pdgRecordID.empty() ? std::string_view{"(unknown)"} : channelData.pdgRecordID};
            if (channelData.parent.empty() or channelData.parent != dataState.g4Name) [[unlikely]] {
                Exception<FatalException>(fmt::format(
                    "Data inconsistency in the {} table: channel {} of state '{}' has parent '{}', expected '{}'.",
                    ProfileName(type), i, dataState.g4Name, channelData.parent.empty() ? "(empty)" : channelData.parent,
                    dataState.g4Name));
            }
            if (channelData.branchingRatio <= 0 or channelData.branchingRatio > 1) [[unlikely]] {
                Exception<FatalException>(fmt::format(
                    "Channel '{}' of state '{}' in the {} table has branching ratio {:.17g} outside (0, 1].",
                    recordID, dataState.g4Name, ProfileName(type), channelData.branchingRatio));
            }
            const auto nDaughters{static_cast<int>(channelData.nDaughters)};
            // Validate the daughter count and the daughter order of the channel
            // class before any daughter is used; a corrupted count must not read
            // the daughter array out of bounds.
            std::unique_ptr<G4VDecayChannel> channel;
            switch (channelData.channelClass) {
            case ChannelClass::PhaseSpace:
                if (nDaughters < 2 or nDaughters > 5) [[unlikely]] {
                    Exception<FatalException>(fmt::format(
                        "Phase-space channel '{}' of state '{}' in the {} table has {} daughters; this integrator supports 2 to 5.",
                        recordID, dataState.g4Name, ProfileName(type), nDaughters));
                }
                // G4PhaseSpaceDecayChannel ignores the daughter names beyond
                // nDaughters; the unused slots of the data row are empty strings.
                channel = std::make_unique<G4PhaseSpaceDecayChannel>(
                    G4String{dataState.g4Name}, channelData.branchingRatio, nDaughters,
                    G4String{channelData.daughters[0]}, G4String{channelData.daughters[1]}, G4String{channelData.daughters[2]},
                    G4String{channelData.daughters[3]}, G4String{channelData.daughters[4]});
                break;
            case ChannelClass::KL3:
                if (nDaughters != 3) [[unlikely]] {
                    Exception<FatalException>(fmt::format(
                        "KL3 channel '{}' of state '{}' has {} daughters, expected 3 (pion, lepton, neutrino).",
                        recordID, dataState.g4Name, nDaughters));
                }
                channel = std::make_unique<G4KL3DecayChannel>(G4String{dataState.g4Name}, channelData.branchingRatio,
                                                              G4String{channelData.daughters[0]},  // pion
                                                              G4String{channelData.daughters[1]},  // lepton
                                                              G4String{channelData.daughters[2]}); // neutrino
                break;
            case ChannelClass::Dalitz:
                if (nDaughters != 3) [[unlikely]] {
                    Exception<FatalException>(fmt::format(
                        "Dalitz channel '{}' of state '{}' has {} daughters, expected 3 (gamma, negative lepton, positive lepton).",
                        recordID, dataState.g4Name, nDaughters));
                }
                if (channelData.daughters[0] != std::string_view{"gamma"}) [[unlikely]] {
                    Exception<FatalException>(fmt::format(
                        "Dalitz channel '{}' of state '{}' must start with gamma, got '{}'.",
                        recordID, dataState.g4Name, channelData.daughters[0]));
                }
                // G4DalitzDecayChannel(parent, BR, lepton, antiLepton); the gamma
                // is implicit and its G4 order is (gamma, lepton, antiLepton).
                channel = std::make_unique<G4DalitzDecayChannel>(G4String{dataState.g4Name}, channelData.branchingRatio,
                                                                 G4String{channelData.daughters[1]},  // negative lepton
                                                                 G4String{channelData.daughters[2]}); // positive lepton
                break;
            [[unlikely]] case ChannelClass::NeutronBeta:
                // The frozen light data policy keeps n/anti-n on
                // G4NeutronBetaDecayChannel; a NeutronBeta row in the generated
                // state data means the data are inconsistent.
                Exception<FatalException>(fmt::format(
                    "Unexpected NeutronBeta channel '{}' in state '{}': neutron and anti-neutron must stay on the Geant4 default table.",
                    recordID, dataState.g4Name));
                break;
            }
            for (int d{}; d < nDaughters; ++d) {
                const auto& daughter{channelData.daughters[d]};
                if (daughter.empty()) [[unlikely]] {
                    Exception<FatalException>(fmt::format(
                        "Data inconsistency in the {} table: channel '{}' of state '{}' has an empty daughter slot.",
                        ProfileName(type), recordID, dataState.g4Name));
                }
                // G4VDecayChannel::FillDaughters silently sets the branching ratio
                // to zero when a daughter cannot be resolved in the particle
                // table, so resolve every daughter here.
                if (particleTable->FindParticle(G4String{daughter}) == nullptr) [[unlikely]] {
                    Exception<FatalException>(fmt::format(
                        "Channel '{}' of state '{}' in the {} table names daughter '{}', which is not in the Geant4 particle table.",
                        recordID, dataState.g4Name, ProfileName(type), daughter));
                }
            }
            const auto branchingRatioDifference{std::abs(channel->GetBR() - channelData.branchingRatio)};
            if (branchingRatioDifference > 1e-9) [[unlikely]] {
                Exception<FatalException>(fmt::format(
                    "Branching-ratio read-back mismatch for channel '{}' of state '{}' in the {} table: constructed {:.17g}, expected {:.17g}, |diff|={:.3g}.",
                    recordID, dataState.g4Name, ProfileName(type), channel->GetBR(), channelData.branchingRatio,
                    branchingRatioDifference));
            }
            decayTable->Insert(channel.release());
        }
        if (decayTable->entries() != dataState.nChannels) [[unlikely]] {
            Exception<FatalException>(fmt::format(
                "State '{}' in the {} table produced {} decay channels, expected {}.",
                dataState.g4Name, ProfileName(type), decayTable->entries(), dataState.nChannels));
        }
        return decayTable;
    }};

    const auto buildProfile{[&](const auto& states, int expectedReplaced) {
        for (auto&& dataState : std::as_const(states)) {
            // The heavy table's StateData carries the profile-specific
            // `keptG4Dummy` column; the light table lists its kept states in a
            // separate array outside `states`.
            if constexpr (requires { dataState.keptG4Dummy; }) {
                if (dataState.keptG4Dummy) {
                    continue;
                }
            }
            if (type == TableType::Light) {
                for (auto&& kept : std::as_const(PDGLightHadronDecayData::keptG4States)) {
                    if (dataState.g4Name == kept.g4Name) [[unlikely]] {
                        Exception<FatalException>(fmt::format(
                            "State '{}' is both in the replaced-state list and in the kept-state list.", dataState.g4Name));
                    }
                }
            }
            const auto particle{particleTable->FindParticle(G4String{dataState.g4Name})};
            if (particle == nullptr) [[unlikely]] {
                Exception<FatalException>(fmt::format(
                    "Geant4 particle '{}' (PDG ID {}) of the {} table was not found in the particle table.",
                    dataState.g4Name, dataState.pdgID, ProfileName(type)));
            }
            if (particle->GetPDGEncoding() != dataState.pdgID) [[unlikely]] {
                Exception<FatalException>(fmt::format(
                    "Geant4 particle '{}' of the {} table has PDG encoding {}, but the generated header expects {}.",
                    dataState.g4Name, ProfileName(type), particle->GetPDGEncoding(), dataState.pdgID));
            }
            originals.emplace(particle, particle->GetDecayTable());
            generated.emplace(particle, buildDecayTable(dataState));
        }
        if (ssize(generated) != expectedReplaced) [[unlikely]] {
            Exception<FatalException>(fmt::format(
                "The {} table built {} decay tables, expected {}.",
                ProfileName(type), generated.size(), expectedReplaced));
        }
    }};
    if (type == TableType::Light) {
        buildProfile(PDGLightHadronDecayData::states, PDGLightHadronDecayData::nStates);
    } else {
        buildProfile(PDGHeavyHadronDecayData::states,
                     PDGHeavyHadronDecayData::nStates - PDGHeavyHadronDecayData::nKeptG4States);
    }

    // Commit the built tables only after every check has passed. The member maps
    // hold non-owning pointers: the particle definitions own the current decay
    // tables and delete them at exit, so releasing the owned pointers here is
    // the ownership transfer to Geant4 and keeps a second owner out of the class.
    table.originalTables = std::move(originals);
    table.installedChannels = 0;
    table.generatedTables.reserve(generated.size());
    for (auto&& [particle, decayTable] : generated) {
        table.installedChannels += decayTable->entries();
        table.generatedTables.emplace(particle, decayTable.release());
    }
}

auto PDGHadronDecayPhysics::Install(TableType type) -> void {
    auto& table{Table(type)};
    if (table.installed) {
        return;
    }
    if (table.originalTables.empty() and not table.generatedTables.empty()) [[unlikely]] {
        // Cannot happen: originals are captured before the first installation.
        Exception<FatalException>(fmt::format(
            "Internal state error: the {} table has generated decay tables but no originals.", ProfileName(type)));
    }
    if (table.generatedTables.empty()) {
        Build(type);
    }
    for (auto&& [particle, decayTable] : std::as_const(table.generatedTables)) {
        particle->SetDecayTable(decayTable);
    }
    table.installed = true;
    if (type == TableType::Light) {
        Mustard::MasterPrintInfo(fmt::format(
            "Installed {} light-hadron decay tables (PDG {}, {} channels).",
            table.generatedTables.size(), PDGLightHadronDecayData::pdgEdition, table.installedChannels));
    } else {
        Mustard::MasterPrintInfo(fmt::format(
            "Installed {} heavy-flavour decay tables (PDG {}, {} channels; {} model channels); {} kept Geant4 dummy states untouched.",
            table.generatedTables.size(), PDGHeavyHadronDecayData::pdgEdition, table.installedChannels,
            CountModelChannels(PDGHeavyHadronDecayData::channels), PDGHeavyHadronDecayData::nKeptG4States));
    }
}

auto PDGHadronDecayPhysics::Restore(TableType type) -> void {
    auto& table{Table(type)};
    if (not table.installed) {
        return;
    }
    for (auto&& [particle, original] : std::as_const(table.originalTables)) {
        particle->SetDecayTable(original);
    }
    table.installed = false;
    Mustard::MasterPrintInfo(fmt::format("Restored {} Geant4 default decay tables of the {} profile.",
                                         table.originalTables.size(), ProfileName(type)));
}

auto PDGHadronDecayPhysics::Status(TableType type) const -> void {
    const auto& table{Table(type)};
    const auto printData{[&](std::string_view edition, std::string_view release, std::string_view tool, std::string_view sha) {
        Mustard::MasterPrintLn("Data of the {} table: PDG edition {} (release {}), tool {}, tables SHA-256 {}.",
                               ProfileName(type), edition, release, tool, sha);
    }};
    const auto keptNames{[](const auto& keptStates) {
        std::string names;
        for (auto&& kept : keptStates) {
            if (not names.empty()) {
                names += ' ';
            }
            names += kept.g4Name;
        }
        return names;
    }};
    const auto replacedStates{table.installed ? static_cast<int>(table.generatedTables.size()) : 0};
    const auto replacedChannels{table.installed ? table.installedChannels : 0};

    Mustard::MasterPrintLn("Status of the {} table: enabled={} installed={}.", ProfileName(type), table.enable ? 1 : 0, table.installed ? 1 : 0);
    if (type == TableType::Light) {
        printData(PDGLightHadronDecayData::pdgEdition, PDGLightHadronDecayData::dataReleaseTimestamp,
                  PDGLightHadronDecayData::toolVersion, PDGLightHadronDecayData::tablesSHA256);
        Mustard::MasterPrintLn("Replaced {}/{} light states and {}/{} channels; {} model channels.",
                               replacedStates, PDGLightHadronDecayData::nStates, replacedChannels, PDGLightHadronDecayData::nChannels,
                               CountModelChannels(PDGLightHadronDecayData::channels));
        Mustard::MasterPrintLn("Kept {} light states on the Geant4 default tables: {}.",
                               PDGLightHadronDecayData::nKeptG4States, keptNames(PDGLightHadronDecayData::keptG4States));
    } else {
        printData(PDGHeavyHadronDecayData::pdgEdition, PDGHeavyHadronDecayData::dataReleaseTimestamp,
                  PDGHeavyHadronDecayData::toolVersion, PDGHeavyHadronDecayData::tablesSHA256);
        Mustard::MasterPrintLn("Replaced {}/{} heavy states and {}/{} channels; {} model channels.",
                               replacedStates, PDGHeavyHadronDecayData::nStates - PDGHeavyHadronDecayData::nKeptG4States,
                               replacedChannels, PDGHeavyHadronDecayData::nChannels,
                               CountModelChannels(PDGHeavyHadronDecayData::channels));
        Mustard::MasterPrintLn("Kept {} heavy states on the Geant4 dummy tables: {}.",
                               PDGHeavyHadronDecayData::nKeptG4States, keptNames(PDGHeavyHadronDecayData::keptG4States));
    }
}

auto PDGHadronDecayPhysics::Dump(TableType type) const -> void {
    const auto& table{Table(type)};
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    const auto printData{[&](std::string_view edition, std::string_view release, std::string_view tool, std::string_view sha) {
        Mustard::MasterPrintLn("Dump data of the {} table: edition={} release={} tool={} tables_sha256={}.",
                               ProfileName(type), edition, release, tool, sha);
    }};
    const auto daughtersString{[](const auto& channel) {
        std::string daughters;
        for (int i{}; i < channel.nDaughters; ++i) {
            if (not daughters.empty()) {
                daughters += ' ';
            }
            daughters += channel.daughters[i];
        }
        return daughters;
    }};
    const auto modelFlagName{[](auto modelFlag) {
        using ModelFlag = decltype(modelFlag);
        switch (modelFlag) {
        case ModelFlag::None:
            return std::string_view{"None"};
        case ModelFlag::ChargeProjected:
            return std::string_view{"ChargeProjected"};
        case ModelFlag::InclusiveDecomposition:
            return std::string_view{"InclusiveDecomposition"};
        case ModelFlag::InclusiveSemileptonic:
            return std::string_view{"InclusiveSemileptonic"};
        case ModelFlag::InclusiveHadronic:
            return std::string_view{"InclusiveHadronic"};
        case ModelFlag::RelativeNormalized:
            return std::string_view{"RelativeNormalized"};
        case ModelFlag::QualitativeDominant:
            return std::string_view{"QualitativeDominant"};
        }
        return std::string_view{"Unknown"};
    }};
    const auto channelClassTag{[](auto channelClass) {
        using ChannelClass = decltype(channelClass);
        switch (channelClass) {
        case ChannelClass::PhaseSpace:
            return std::string_view{"PhaseSpace"};
        case ChannelClass::KL3:
            return std::string_view{"KL3"};
        case ChannelClass::Dalitz:
            return std::string_view{"Dalitz"};
        case ChannelClass::NeutronBeta:
            return std::string_view{"NeutronBeta"};
        }
        return std::string_view{"Unknown"};
    }};
    const auto channelDaughters{[](const G4VDecayChannel* channel) {
        std::string daughters;
        for (int i{}; i < channel->GetNumberOfDaughters(); ++i) {
            if (not daughters.empty()) {
                daughters += ' ';
            }
            daughters += channel->GetDaughterName(i);
        }
        return daughters;
    }};
    const auto dumpG4Table{[&](std::string_view name, int pdgID, const G4DecayTable* decayTable) {
        Mustard::MasterPrintLn("Dump Geant4 state={} table={} pdgID={} n={}.",
                               name, ProfileName(type), pdgID, decayTable != nullptr ? decayTable->entries() : 0);
        if (decayTable == nullptr) {
            return;
        }
        for (int i{}; i < decayTable->entries(); ++i) {
            const auto channel{decayTable->GetDecayChannel(i)};
            Mustard::MasterPrintLn("Dump channel={} state={} table={} class={} model=n/a branchingRatio={:.17g} daughters={}.",
                                   i, name, ProfileName(type), ChannelTag(channel), channel->GetBR(), channelDaughters(channel));
        }
    }};
    const auto dumpInstalledTable{[&](const auto& dataState) {
        Mustard::MasterPrintLn("Dump state={} table={} pdgID={} n={}.",
                               dataState.g4Name, ProfileName(type), dataState.pdgID, dataState.nChannels);
        // G4DecayTable::Insert sorts channels by branching ratio; print the
        // header-order channels so that each model flag stays with its channel.
        for (int i{}; i < dataState.nChannels; ++i) {
            const auto& channel{dataState.channels[i]};
            Mustard::MasterPrintLn("Dump channel={} state={} table={} class={} model={} branchingRatio={:.17g} daughters={}.",
                                   i, dataState.g4Name, ProfileName(type), channelClassTag(channel.channelClass),
                                   modelFlagName(channel.modelFlag), channel.branchingRatio, daughtersString(channel));
        }
    }};

    if (type == TableType::Light) {
        printData(PDGLightHadronDecayData::pdgEdition, PDGLightHadronDecayData::dataReleaseTimestamp,
                  PDGLightHadronDecayData::toolVersion, PDGLightHadronDecayData::tablesSHA256);
    } else {
        printData(PDGHeavyHadronDecayData::pdgEdition, PDGHeavyHadronDecayData::dataReleaseTimestamp,
                  PDGHeavyHadronDecayData::toolVersion, PDGHeavyHadronDecayData::tablesSHA256);
    }

    const auto dumpProfile{[&](const auto& states) {
        for (auto&& dataState : std::as_const(states)) {
            // The heavy table's StateData carries the profile-specific
            // `keptG4Dummy` column; the light table lists its kept states in a
            // separate array outside `states`.
            if constexpr (requires { dataState.keptG4Dummy; }) {
                if (dataState.keptG4Dummy) {
                    const auto particle{particleTable->FindParticle(G4String{dataState.g4Name})};
                    dumpG4Table(dataState.g4Name, dataState.pdgID, particle != nullptr ? particle->GetDecayTable() : nullptr);
                    continue;
                }
            }
            const auto particle{particleTable->FindParticle(G4String{dataState.g4Name})};
            const auto decayTable{particle != nullptr ? particle->GetDecayTable() : nullptr};
            const auto generated{table.generatedTables.find(particle)};
            if (table.installed and generated != table.generatedTables.end() and generated->second == decayTable) {
                dumpInstalledTable(dataState);
                continue;
            }
            if (table.installed) [[unlikely]] {
                // The single dump defense: the effective table of an installed
                // state is not the one this physics constructor installed.
                Mustard::MasterPrintWarning(fmt::format(
                    "The effective decay table of state '{}' is not the installed PDG {} table; the effective table is dumped.",
                    dataState.g4Name, ProfileName(type)));
            }
            dumpG4Table(dataState.g4Name, dataState.pdgID, decayTable);
        }
    }};
    if (type == TableType::Light) {
        dumpProfile(PDGLightHadronDecayData::states);
        for (int i{}; i < PDGLightHadronDecayData::nKeptG4States; ++i) {
            const auto& kept{PDGLightHadronDecayData::keptG4States[i]};
            const auto particle{particleTable->FindParticle(G4String{kept.g4Name})};
            dumpG4Table(kept.g4Name, particle != nullptr ? particle->GetPDGEncoding() : 0,
                        particle != nullptr ? particle->GetDecayTable() : nullptr);
        }
    } else {
        dumpProfile(PDGHeavyHadronDecayData::states);
    }
}

auto PDGHadronDecayPhysics::ProfileName(TableType type) -> std::string_view {
    return type == TableType::Light ? "light" : "heavy";
}

auto PDGHadronDecayPhysics::ChannelTag(const G4VDecayChannel* channel) -> std::string {
    if (dynamic_cast<const G4DalitzDecayChannel*>(channel) != nullptr) {
        return "Dalitz";
    }
    if (dynamic_cast<const G4KL3DecayChannel*>(channel) != nullptr) {
        return "KL3";
    }
    if (dynamic_cast<const G4NeutronBetaDecayChannel*>(channel) != nullptr) {
        return "NeutronBeta";
    }
    if (dynamic_cast<const G4PhaseSpaceDecayChannel*>(channel) != nullptr) {
        return "PhaseSpace";
    }
    return fmt::format("Other({})", channel->GetKinematicsName());
}

} // namespace Mustard::Geant4X::inline Physics
