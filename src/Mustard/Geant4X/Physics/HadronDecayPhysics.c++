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

#include "Mustard/Env/BasicEnv.h++"
#include "Mustard/Geant4X/DecayChannel/PhaseSpaceDecayChannel.h++"
#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/FixedG4HadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/PDGHadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayPhysics.h++"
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
#include "G4PionRadiativeDecayChannel.hh"
#include "G4String.hh"
#include "G4VDecayChannel.hh"
#include "G4Version.hh"

#include "muc/numeric"

#include "fmt/format.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace Mustard::Geant4X::inline Physics {

HadronDecayPhysics::HadronDecayPhysics(int verbose) :
    G4VPhysicsConstructor{"HadronDecayPhysics"},
    fEnabled{true},
    fBuilt{false},
    fInstalled{false},
    fApplied{},
    fSkipped{},
    fInstallWarnings{},
    fCheck{},
    fCheckValid{false},
    fMessengerRegister{this} {
    verboseLevel = verbose;
}

auto HadronDecayPhysics::Install() -> void {
    if (fBuilt) {
        if (fEnabled and not fInstalled) {
            Apply();
        } else if (not fEnabled and fInstalled) {
            Restore();
        }
        return;
    }

    // Bc particles may get their default tables from the hadronic builder rather
    // than the reference physics list; build them before capturing any originals.
    if (G4HadronicParameters::Instance()->EnableBCParticles()) {
        G4HadronicBuilder::BuildDecayTableForBCHadrons();
    }

    const auto particleTable{G4ParticleTable::GetParticleTable()};
    struct Pending {
        AppliedTable applied;
        std::unique_ptr<G4DecayTable> replacement;
    };
    std::vector<Pending> pending;
    std::vector<SkippedState> skipped;
    std::vector<std::string> installWarnings;
    std::unordered_set<std::string> seen;

    const auto buildStates{[&](auto&& states, const auto& channels, bool generated, bool fixedG4Table) {
        const std::span<const ChannelData> channelSpan{channels};
        for (auto&& state : states) {
            const std::string name{state.parentName};
            if (not seen.insert(name).second) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.HadronDecayPhysics.DuplicateState",
                    fmt::format("Duplicate state '{}' in the runtime headers.", name));
            }
            if (state.firstChannel < 0 or state.channelCount <= 0 or state.firstChannel + state.channelCount > ssize(channelSpan)) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.HadronDecayPhysics.ChannelRangeOutsideHeader",
                    fmt::format(
                        "State '{}' has a channel range outside its header (first={}, count={}, total={}).",
                        name, state.firstChannel, state.channelCount, ssize(channelSpan)));
            }
            const auto particle{particleTable->FindParticle(G4String{name})};
            if (particle == nullptr) {
                skipped.push_back({name, "parent not defined in the particle table"});
                continue;
            }
            if (particle->GetPDGEncoding() != state.pdgID) {
                installWarnings.push_back(fmt::format(
                    "State '{}' has PDG encoding {}, header expects {}.",
                    name, particle->GetPDGEncoding(), state.pdgID));
            }
            if (static_cast<bool>(particle->IsShortLived()) != state.shortLived) {
                installWarnings.push_back(fmt::format(
                    "State '{}' has short-lived flag {}, header expects {}.",
                    name, particle->IsShortLived() ? "true" : "false", state.shortLived ? "true" : "false"));
            }
            const auto shortLived{static_cast<bool>(particle->IsShortLived())};
            const auto stateChannels{channelSpan.subspan(static_cast<std::size_t>(state.firstChannel), static_cast<std::size_t>(state.channelCount))};
            std::string skipReason;
            std::unique_ptr<G4DecayTable> replacement{BuildTable(*particle, state, stateChannels, shortLived, fixedG4Table, skipReason)};
            if (replacement == nullptr) {
                skipped.push_back({name, skipReason.empty() ? "table could not be built" : skipReason});
                continue;
            }
            const auto original{particle->GetDecayTable()};
            Pending entry{
                {particle, original, nullptr, state.channelCount, generated},
                std::move(replacement)
            };
            pending.push_back(std::move(entry));
        }
    }};
    buildStates(PDGHadronDecayData::StateTable(), PDGHadronDecayData::ChannelTable(), true, false);
    buildStates(FixedG4HadronDecayData::StateTable(), FixedG4HadronDecayData::ChannelTable(), false, true);

    fApplied.reserve(pending.size());
    for (auto&& entry : pending) {
        entry.applied.replacement = entry.replacement.release();
        fApplied.push_back(entry.applied);
    }
    fSkipped = std::move(skipped);
    fInstallWarnings = std::move(installWarnings);
    fBuilt = true;
    if (fEnabled) {
        Apply();
    } else {
        fInstalled = false;
        fCheckValid = false;
    }
}

auto HadronDecayPhysics::Enable(bool enabled) -> void {
    fEnabled = enabled;
    if (not fBuilt) {
        return;
    }
    if (enabled) {
        if (not fInstalled) {
            Apply();
        }
    } else if (fInstalled) {
        Restore();
    }
}

auto HadronDecayPhysics::Status() const -> void {
    Mustard::MasterPrintLn(
        "Hadron decay tables: enabled={} built={} installed={}.",
        fEnabled ? "true" : "false", fBuilt ? "true" : "false", fInstalled ? "true" : "false");
    Mustard::MasterPrintLn(
        "Data: PDG {}; G4 snapshot {} (compiled {}); physical SHA-256 {}; fix SHA-256 {}.",
        HadronDecayDataCommon::PDGEdition(), HadronDecayDataCommon::G4Version(), CompileTimeG4Version(),
        PDGHadronDecayData::DataSHA256(), FixedG4HadronDecayData::DataSHA256());
    Mustard::MasterPrintLn(
        "Header contract: {} generated states/{} channels; {} fixed G4-default states/{} channels; "
        "daughter limits phase-space={} short-lived={}.",
        PDGHadronDecayData::StateCount(), PDGHadronDecayData::ChannelCount(),
        FixedG4HadronDecayData::StateCount(), FixedG4HadronDecayData::ChannelCount(),
        HadronDecayDataCommon::PhaseSpaceMaxDaughters(),
        HadronDecayDataCommon::ShortLivedDecayMaxDaughters());
    if (not fBuilt) {
        Mustard::MasterPrintLn("Tables are not built yet; ConstructParticle has not run.");
        return;
    }
    int generatedStates{};
    int fixedStates{};
    int generatedChannels{};
    int fixedChannels{};
    int capturedOriginals{};
    int appliedHadron{};
    for (auto&& entry : std::as_const(fApplied)) {
        if (entry.generated) {
            ++generatedStates;
            generatedChannels += entry.channelCount;
        } else {
            ++fixedStates;
            fixedChannels += entry.channelCount;
        }
        if (entry.original != nullptr) {
            ++capturedOriginals;
        }
        const std::string_view particleType{entry.particle->GetParticleType()};
        if (particleType == "meson" or particleType == "baryon") {
            ++appliedHadron;
        }
    }
    Mustard::MasterPrintLn(
        "Applied tables: {}/{} generated states ({} channels), {}/{} fixed G4-default states ({} channels); "
        "captured originals={}; skipped expected states={}; installation warnings={}.",
        generatedStates, PDGHadronDecayData::StateCount(), generatedChannels,
        fixedStates, FixedG4HadronDecayData::StateCount(),
        fixedChannels, capturedOriginals, ssize(fSkipped), ssize(fInstallWarnings));
    if (fCheckValid and fInstalled) {
        const auto appliedStates{generatedStates + fixedStates};
        int skippedLiveTables{};
        int skippedLiveHadron{};
        if (const auto particleTable{G4ParticleTable::GetParticleTable()}) {
            for (auto&& skipped : std::as_const(fSkipped)) {
                const auto particle{particleTable->FindParticle(G4String{skipped.name})};
                if (particle == nullptr or particle->GetDecayTable() == nullptr) {
                    continue;
                }
                ++skippedLiveTables;
                const std::string_view particleType{particle->GetParticleType()};
                if (particleType == "meson" or particleType == "baryon") {
                    ++skippedLiveHadron;
                }
            }
        }
        const auto untouchedTotal{fCheck.totalTables - appliedStates - skippedLiveTables};
        const auto untouchedHadron{fCheck.hadronTables - appliedHadron - skippedLiveHadron};
        const auto untouchedOther{untouchedTotal - untouchedHadron};
        Mustard::MasterPrintLn(
            "Post-install check: live tables={}, hadron tables={}, untouched G4-default tables={} "
            "({} hadron + {} non-hadron), short-lived={}, empty={}, zero-BR={}, no-open nominal={}, "
            "no-open floor={}, short-lived limit violations={}, unknown-class={}.",
            fCheck.totalTables, fCheck.hadronTables, untouchedTotal, untouchedHadron, untouchedOther,
            fCheck.shortLivedTables, fCheck.emptyTables, fCheck.zeroBRTables, fCheck.noOpenNominal,
            fCheck.noOpenFloor, fCheck.shortLivedLimitViolations, fCheck.unknownClasses);
    } else {
        Mustard::MasterPrintLn("Post-install check: not active (tables are built but disabled; the original tables are live).");
    }
    const auto printList{[&](std::string_view label, const auto& items, auto&& format) {
        if (items.empty()) {
            return;
        }
        constexpr int maxPrinted{8};
        const auto total{ssize(items)};
        Mustard::MasterPrintLn("{} ({}):", label, total);
        for (int i{}; i < total; ++i) {
            if (i >= maxPrinted) {
                Mustard::MasterPrintLn("  ... and {} more", total - maxPrinted);
                break;
            }
            Mustard::MasterPrintLn("  - {}", format(items[i]));
        }
    }};
    printList("Skipped expected states", fSkipped, [](const auto& skipped) {
        return fmt::format("{}: {}", skipped.name, skipped.reason);
    });
    printList("Installation warnings", fInstallWarnings, [](const auto& warning) { return warning; });
}

auto HadronDecayPhysics::Dump() const -> void {
    Mustard::MasterPrintLn(
        "Hadron decay table dump: enabled={} built={} installed={}; effective tables are {}.",
        fEnabled ? "true" : "false", fBuilt ? "true" : "false", fInstalled ? "true" : "false",
        fInstalled ? "replacement tables" : "original tables");
    if (not fBuilt) {
        return;
    }
    for (auto&& entry : std::as_const(fApplied)) {
        const auto table{fInstalled ? entry.replacement : entry.original};
        if (table == nullptr) {
            Mustard::MasterPrintLn("State {} ({}): no live decay table.", entry.particle->GetParticleName(),
                                   entry.generated ? "generated" : "fixed-G4-default");
            continue;
        }
        Mustard::MasterPrintLn("State {} ({}): {} channels.", entry.particle->GetParticleName(),
                               entry.generated ? "generated" : "fixed-G4-default", table->entries());
        for (int i{}; i < table->entries(); ++i) {
            const auto channel{table->GetDecayChannel(i)};
            if (channel == nullptr) {
                Mustard::MasterPrintLn("  channel {}: <null>", i);
                continue;
            }
            std::string daughters;
            for (int j{}; j < channel->GetNumberOfDaughters(); ++j) {
                if (not daughters.empty()) {
                    daughters += ' ';
                }
                daughters += channel->GetDaughterName(j);
            }
            Mustard::MasterPrintLn("  channel {}: BR={:.9g} daughters=[{}]", i, channel->GetBR(), daughters);
        }
    }
}

auto HadronDecayPhysics::Version() const -> void {
    Mustard::MasterPrintLn(
        "Hadron decay data version: PDG {}; G4 snapshot {} (compiled {}); physical SHA-256 {}; fix SHA-256 {}.",
        HadronDecayDataCommon::PDGEdition(), HadronDecayDataCommon::G4Version(), CompileTimeG4Version(),
        PDGHadronDecayData::DataSHA256(), FixedG4HadronDecayData::DataSHA256());
}

auto HadronDecayPhysics::Apply() -> void {
    if (not fBuilt or fInstalled) {
        return;
    }
    for (auto&& entry : fApplied) {
        entry.particle->SetDecayTable(entry.replacement);
    }
    fInstalled = true;
    CheckAndWarn();
}

auto HadronDecayPhysics::Restore() -> void {
    if (not fBuilt or not fInstalled) {
        return;
    }
    for (auto&& entry : fApplied) {
        entry.particle->SetDecayTable(entry.original);
    }
    fInstalled = false;
    fCheckValid = false;
}

auto HadronDecayPhysics::CheckLiveTables() const -> CheckResult {
    CheckResult result{};
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    if (particleTable == nullptr) {
        return result;
    }
    const auto iterator{particleTable->GetIterator()};
    if (iterator == nullptr) {
        return result;
    }
    iterator->reset();
    while ((*iterator)()) {
        const auto particle{iterator->value()};
        if (particle == nullptr) {
            continue;
        }
        const auto table{particle->GetDecayTable()};
        if (table == nullptr) {
            continue;
        }
        ++result.totalTables;
        const std::string_view particleType{particle->GetParticleType()};
        if (particleType != "meson" and particleType != "baryon") {
            continue;
        }
        ++result.hadronTables;
        if (particle->IsShortLived()) {
            ++result.shortLivedTables;
        }
    }

    // Report issues only for the replacement tables installed by this
    // physics constructor; unrelated live G4-default tables belong to the physics list.
    for (auto&& entry : std::as_const(fApplied)) {
        const auto table{entry.replacement};
        if (table == nullptr) {
            continue;
        }
        ++result.installedTables;
        const std::string_view particleType{entry.particle->GetParticleType()};
        if (particleType == "meson" or particleType == "baryon") {
            ++result.installedHadronTables;
        }
        const auto entries{table->entries()};
        if (entries == 0) {
            ++result.emptyTables;
            ++result.zeroBRTables;
            ++result.noOpenNominal;
            ++result.noOpenFloor;
            continue;
        }
        const auto check{CheckLiveTable(*entry.particle, *table)};
        if (check.sumBR <= 0.0) {
            ++result.zeroBRTables;
        }
        if (not check.anyOpenNominal) {
            ++result.noOpenNominal;
        }
        if (not check.anyOpenFloor) {
            ++result.noOpenFloor;
        }
        if (check.shortLivedLimitViolation) {
            ++result.shortLivedLimitViolations;
        }
        if (check.unknownClass) {
            ++result.unknownClasses;
        }
    }
    return result;
}

auto HadronDecayPhysics::CheckAndWarn() -> void {
    fCheck = CheckLiveTables();
    fCheckValid = true;

    if (not fSkipped.empty()) {
        MasterException<JustWarning>(
            "Mustard.HadronDecayPhysics.SkippedStates",
            fmt::format(
                "Skipped {} expected state(s) because of the live particle table; "
                "run /Mustard/Physics/HadronDecay/Status for the list.",
                ssize(fSkipped)));
    }
    if (not fInstallWarnings.empty()) {
        MasterException<JustWarning>(
            "Mustard.HadronDecayPhysics.InstallationWarnings",
            fmt::format(
                "{} installation warning(s) about particle encoding or short-lived flag differences; "
                "run /Mustard/Physics/HadronDecay/Status for the list.",
                ssize(fInstallWarnings)));
    }
    if (fCheck.noOpenNominal > 0 or fCheck.noOpenFloor > 0 or fCheck.shortLivedLimitViolations > 0 or fCheck.unknownClasses > 0) {
        MasterException<JustWarning>(
            "Mustard.HadronDecayPhysics.PostInstallCheckFailed",
            fmt::format(
                "Post-install check of {} installed decay tables ({} hadron) found {} no-open at nominal mass, "
                "{} no-open at the dynamic floor, {} short-lived limit violation(s), and {} unknown-class table(s); "
                "the installed tables are not fail-closed.",
                fCheck.installedTables, fCheck.installedHadronTables, fCheck.noOpenNominal, fCheck.noOpenFloor,
                fCheck.shortLivedLimitViolations, fCheck.unknownClasses));
    }
}

auto HadronDecayPhysics::BuildTable(const G4ParticleDefinition& parent, const StateData& state, std::span<const ChannelData> channels,
                                    bool shortLived, bool fixedG4Table, std::string& skipReason) -> G4DecayTable* {
    skipReason.clear();
    const std::string stateName{state.parentName};
    if (state.firstChannel < 0 or state.channelCount <= 0 or ssize(channels) != state.channelCount) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.HadronDecayPhysics.InvalidChannelRange",
            fmt::format(
                "State '{}' has an invalid channel range (first={}, count={}, available={}).",
                stateName, state.firstChannel, state.channelCount, ssize(channels)));
    }

    static_assert(PhaseSpaceDecayChannel::MaxDaughters() == HadronDecayDataCommon::PhaseSpaceMaxDaughters());
    const auto phaseSpaceLimit{HadronDecayDataCommon::PhaseSpaceMaxDaughters()};
    const auto shortLivedLimit{HadronDecayDataCommon::ShortLivedDecayMaxDaughters()};
    const auto isShortLived{state.shortLived or shortLived};
    const auto particleTable{G4ParticleTable::GetParticleTable()};

    double sumBR{};
    for (int i{}; i < ssize(channels); ++i) {
        const auto& ch{channels[i]};
        const auto channelTypeOK{
            (fixedG4Table ? ch.channelType == ChannelType::FromG4Default : ch.channelType == ChannelType::Physical) or
            ch.channelType == ChannelType::TechnicalFallback};
        if (not channelTypeOK) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.ChannelTypeMismatch",
                fmt::format(
                    "Channel of state '{}' has a channel type inconsistent with its source header.", stateName));
        }
        if (not std::isfinite(ch.branchingRatio) or ch.branchingRatio <= 0 or ch.branchingRatio > 1) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.InvalidBranchingRatio",
                fmt::format(
                    "Channel of state '{}' has branching ratio {:.17g} outside (0, 1].",
                    stateName, ch.branchingRatio));
        }
        const auto n{ch.daughterCount};
        if (n < 1 or n > phaseSpaceLimit) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.UnsupportedDaughterCount",
                fmt::format(
                    "Channel of state '{}' has {} daughters; the supported range is 1 to {}.",
                    stateName, n, phaseSpaceLimit));
        }
        if (isShortLived and n > shortLivedLimit) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.ShortLivedDaughterCountExceeded",
                fmt::format(
                    "Channel of state '{}' has {} daughters, exceeding the short-lived decay limit of {}.",
                    stateName, n, shortLivedLimit));
        }
        switch (ch.channelClass) {
        case ChannelClass::PhaseSpace:
            break;
        case ChannelClass::KL3:
        case ChannelClass::Dalitz:
        case ChannelClass::NeutronBeta:
        case ChannelClass::PionRadiative:
            if (n != 3) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.HadronDecayPhysics.SpecialChannelDaughterCount",
                    fmt::format(
                        "Special channel of state '{}' has {} daughters; expected 3.",
                        stateName, n));
            }
            break;
        default:
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.UnknownChannelClass",
                fmt::format(
                    "Channel of state '{}' has an unknown channel class.", stateName));
        }
        for (int j{}; j < n; ++j) {
            const auto daughterName{ch.daughterName[j]};
            if (daughterName.empty()) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.HadronDecayPhysics.EmptyDaughterName",
                    fmt::format(
                        "Channel of state '{}' has an empty daughter name at slot {}.", stateName, j));
            }
            if (particleTable->FindParticle(G4String{daughterName}) == nullptr) {
                skipReason = fmt::format("missing daughter '{}'", daughterName);
                return nullptr;
            }
        }
        sumBR += ch.branchingRatio;
    }
    if (not muc::isclose(sumBR, 1.)) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.HadronDecayPhysics.BranchingRatiosNotNormalized",
            fmt::format(
                "State '{}' branching fractions sum to {:.17g}, expected 1.", stateName, sumBR));
    }

    auto table{std::make_unique<G4DecayTable>()};
    const auto& parentName{parent.GetParticleName()};
    for (int i{}; i < ssize(channels); ++i) {
        const auto& channelData{channels[i]};
        const auto n{channelData.daughterCount};
        std::array<std::string_view, HadronDecayDataCommon::PhaseSpaceMaxDaughters()> daughterNames{};
        for (int j{}; j < n; ++j) {
            daughterNames[j] = channelData.daughterName[j];
        }
        const auto temporaryBR{1.0 - static_cast<double>(i) / ssize(channels)};
        std::unique_ptr<G4VDecayChannel> channel;
        switch (channelData.channelClass) {
        case ChannelClass::PhaseSpace:
            channel = std::make_unique<PhaseSpaceDecayChannel>(parentName, temporaryBR, std::span{daughterNames}.first(n));
            break;
        case ChannelClass::KL3:
            channel = std::make_unique<G4KL3DecayChannel>(
                parentName, temporaryBR, G4String{daughterNames[0]}, G4String{daughterNames[1]}, G4String{daughterNames[2]});
            break;
        case ChannelClass::Dalitz:
            channel = std::make_unique<G4DalitzDecayChannel>(
                parentName, temporaryBR, G4String{daughterNames[1]}, G4String{daughterNames[2]});
            break;
        case ChannelClass::NeutronBeta:
            channel = std::make_unique<G4NeutronBetaDecayChannel>(parentName, temporaryBR);
            break;
        case ChannelClass::PionRadiative:
            channel = std::make_unique<G4PionRadiativeDecayChannel>(parentName, temporaryBR);
            break;
        default:
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.UnsupportedChannelClass",
                fmt::format(
                    "State '{}' has an unsupported channel class while building.", stateName));
        }
        if (channel == nullptr or channel->GetParent() != &parent) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.ChannelConstructionFailed",
                fmt::format(
                    "Could not construct a channel for state '{}' with parent '{}'.",
                    stateName, parentName));
        }
        table->Insert(channel.release());
        if (table->entries() != i + 1) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.HadronDecayPhysics.DecayTableRejectedChannel",
                fmt::format(
                    "Geant4 decay table rejected channel {} of state '{}'.", i, stateName));
        }
    }
    if (table->entries() != ssize(channels)) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.HadronDecayPhysics.ChannelCountMismatch",
            fmt::format(
                "Built {} channels for state '{}', expected {}.",
                table->entries(), stateName, ssize(channels)));
    }
    for (int i{}; i < ssize(channels); ++i) {
        table->GetDecayChannel(i)->SetBR(channels[i].branchingRatio);
    }
    return table.release();
}

auto HadronDecayPhysics::DecayChannelAllowed(const G4VDecayChannel& channel) -> bool {
    // Untouched Geant4-default tables can still hold native G4 phase-space channels.
    return dynamic_cast<const PhaseSpaceDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4PhaseSpaceDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4KL3DecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4DalitzDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4NeutronBetaDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4PionRadiativeDecayChannel*>(&channel) != nullptr;
}

auto HadronDecayPhysics::CompileTimeG4Version() -> std::string {
    return fmt::format("{}.{}.{}", G4VERSION_NUMBER / 100, (G4VERSION_NUMBER / 10) % 10, G4VERSION_NUMBER % 10);
}

auto HadronDecayPhysics::CheckLiveTable(const G4ParticleDefinition& particle, const G4DecayTable& table) -> TableCheck {
    TableCheck result;
    const auto nominalMass{particle.GetPDGMass()};
    const auto width{particle.GetPDGWidth()};
    const auto floorMass{std::max(0.0, nominalMass - HadronDecayDataCommon::DynamicMassFloorFactor() * width)};
    const auto shortLivedLimit{HadronDecayDataCommon::ShortLivedDecayMaxDaughters()};
    const auto entries{table.entries()};
    for (int i{}; i < entries; ++i) {
        const auto channel{table.GetDecayChannel(i)};
        if (channel == nullptr) {
            result.unknownClass = true;
            continue;
        }
        result.sumBR += channel->GetBR();
        if (particle.IsShortLived() and channel->GetNumberOfDaughters() > shortLivedLimit) {
            result.shortLivedLimitViolation = true;
        }
        if (not DecayChannelAllowed(*channel)) {
            result.unknownClass = true;
        }
        if (channel->GetBR() > 0 and channel->IsOKWithParentMass(nominalMass)) {
            result.anyOpenNominal = true;
        }
        if (channel->GetBR() > 0 and channel->IsOKWithParentMass(floorMass)) {
            result.anyOpenFloor = true;
        }
    }
    return result;
}

} // namespace Mustard::Geant4X::inline Physics
