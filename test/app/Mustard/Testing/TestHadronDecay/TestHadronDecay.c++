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

#include "Mustard/CLI/BasicCLI.h++"
#include "Mustard/Env/MPIEnv.h++"
#include "Mustard/Geant4X/Decay/HadronDecayMakeSpin.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/FixG4HadronDecayTableData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/PDGHadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayInstaller.h++"
#include "Mustard/Geant4X/Physics/HadronDecayMakeSpinPhysics.h++"
#include "Mustard/Geant4X/Physics/HadronDecayPhysics.h++"
#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/IO/Print.h++"
#include "Mustard/Testing/TestHadronDecay/TestHadronDecay.h++"

#include "G4AntiNeutrinoMu.hh"
#include "G4ApplicationState.hh"
#include "G4DalitzDecayChannel.hh"
#include "G4DecayProcessType.hh"
#include "G4DecayTable.hh"
#include "G4DynamicParticle.hh"
#include "G4HadronicParameters.hh"
#include "G4KL3DecayChannel.hh"
#include "G4MuonDecayChannel.hh"
#include "G4MuonMinus.hh"
#include "G4MuonPlus.hh"
#include "G4NeutrinoMu.hh"
#include "G4NeutronBetaDecayChannel.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4PhaseSpaceDecayChannel.hh"
#include "G4PhysListFactory.hh"
#include "G4PionRadiativeDecayChannel.hh"
#include "G4ProcessManager.hh"
#include "G4ProcessVector.hh"
#include "G4RunManager.hh"
#include "G4StateManager.hh"
#include "G4Step.hh"
#include "G4String.hh"
#include "G4TauLeptonicDecayChannel.hh"
#include "G4ThreeVector.hh"
#include "G4Track.hh"
#include "G4UImanager.hh"
#include "G4VDecayChannel.hh"
#include "G4VExceptionHandler.hh"
#include "G4VModularPhysicsList.hh"
#include "G4VParticleChange.hh"

#include "fmt/format.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <source_location>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace Mustard::Testing {

namespace {

namespace TestHadronDecaySection {

namespace HData = Mustard::Geant4X::HadronDecayData;
using HData::ChannelClass;
using HData::ChannelData;
using HData::ChannelType;
using HData::HadronDecayDataCommon;
using Mustard::Geant4X::Decay::HadronDecayMakeSpin;
using Mustard::Geant4X::Physics::FixG4HadronDecayTableData;
using Mustard::Geant4X::Physics::HadronDecayInstaller;
using Mustard::Geant4X::Physics::HadronDecayMakeSpinPhysics;
using Mustard::Geant4X::Physics::HadronDecayPhysics;
using Mustard::Geant4X::Physics::PDGHadronDecayData;

struct TableSnapshot {
    G4DecayTable* pointer{};
    int entries{};
    std::string fingerprint;
};

struct MissingDaughterCandidate {
    std::string parent;
    std::string daughter;
};

class WarningRecorder : public G4VExceptionHandler {
public:
    struct Entry {
        std::string origin;
        std::string code;
        G4ExceptionSeverity severity;
        std::string description;
    };

    auto Notify(const char* originOfException, const char* exceptionCode, G4ExceptionSeverity severity, const char* description) -> G4bool override {
        fEntries.push_back({originOfException != nullptr ? originOfException : "",
                            exceptionCode != nullptr ? exceptionCode : "",
                            severity,
                            description != nullptr ? description : ""});
        return false;
    }
    auto Entries() const -> const auto& { return fEntries; }

private:
    std::vector<Entry> fEntries;
};

auto FindDecayParticle(std::string_view name) -> G4ParticleDefinition* {
    return G4ParticleTable::GetParticleTable()->FindParticle(G4String{name});
}

auto DecayTableFingerprint(const G4DecayTable* table) -> std::string {
    if (table == nullptr) {
        return "<null>";
    }
    std::string result{fmt::format("entries={}", table->entries())};
    for (int i{}; i < table->entries(); ++i) {
        const auto channel{table->GetDecayChannel(i)};
        if (channel == nullptr) {
            result += ";<null>";
            continue;
        }
        result += fmt::format(";{:.17g}", channel->GetBR());
        result += '[';
        for (int j{}; j < channel->GetNumberOfDaughters(); ++j) {
            if (j > 0) {
                result += ',';
            }
            result += channel->GetDaughterName(j);
        }
        result += ']';
    }
    return result;
}

auto SnapshotDecayTables() -> std::unordered_map<std::string, TableSnapshot> {
    std::unordered_map<std::string, TableSnapshot> result;
    const auto table{G4ParticleTable::GetParticleTable()};
    const auto iterator{table->GetIterator()};
    iterator->reset();
    while ((*iterator)()) {
        const auto particle{iterator->value()};
        if (particle == nullptr) {
            continue;
        }
        const auto decay{particle->GetDecayTable()};
        if (decay == nullptr) {
            continue;
        }
        result.emplace(std::string{particle->GetParticleName()}, TableSnapshot{decay, decay->entries(), DecayTableFingerprint(decay)});
    }
    return result;
}

auto CheckCondition(bool condition, std::string_view message, const std::source_location& location = std::source_location::current()) -> bool {
    if (not condition) {
        PrintError(fmt::format("Check failed: {}.", message), location);
    }
    return condition;
}

auto CheckDecayTableSnapshot(const std::unordered_map<std::string, TableSnapshot>& actual,
                             const std::unordered_map<std::string, TableSnapshot>& expected,
                             bool compareFingerprint,
                             std::string_view context) -> bool {
    if (not CheckCondition(ssize(actual) == ssize(expected),
                           fmt::format("{}: live table count {} != expected {}", context, ssize(actual), ssize(expected)))) {
        return false;
    }
    for (auto&& [name, snapshot] : std::as_const(expected)) {
        const auto iterator{actual.find(name)};
        if (not CheckCondition(iterator != actual.end(), fmt::format("{}: expected table '{}' is missing", context, name))) {
            return false;
        }
        if (not CheckCondition(iterator->second.pointer == snapshot.pointer, fmt::format("{}: table '{}' has a different pointer", context, name))) {
            return false;
        }
        if (compareFingerprint and not CheckCondition(iterator->second.fingerprint == snapshot.fingerprint,
                                                      fmt::format("{}: table '{}' has different content", context, name))) {
            return false;
        }
    }
    return true;
}

auto ChannelClassName(ChannelClass channelClass) -> std::string_view {
    switch (channelClass) {
    case ChannelClass::PhaseSpace:
        return "PhaseSpace";
    case ChannelClass::KL3:
        return "KL3";
    case ChannelClass::Dalitz:
        return "Dalitz";
    case ChannelClass::NeutronBeta:
        return "NeutronBeta";
    case ChannelClass::PionRadiative:
        return "PionRadiative";
    }
    return "unknown";
}

auto ChannelClassMatches(ChannelClass expected, const G4VDecayChannel* channel) -> bool {
    switch (expected) {
    case ChannelClass::PhaseSpace:
        return dynamic_cast<const G4PhaseSpaceDecayChannel*>(channel) != nullptr;
    case ChannelClass::KL3:
        return dynamic_cast<const G4KL3DecayChannel*>(channel) != nullptr;
    case ChannelClass::Dalitz:
        return dynamic_cast<const G4DalitzDecayChannel*>(channel) != nullptr;
    case ChannelClass::NeutronBeta:
        return dynamic_cast<const G4NeutronBetaDecayChannel*>(channel) != nullptr;
    case ChannelClass::PionRadiative:
        return dynamic_cast<const G4PionRadiativeDecayChannel*>(channel) != nullptr;
    }
    return false;
}

auto KnownChannelClass(const G4VDecayChannel* channel) -> bool {
    return dynamic_cast<const G4PhaseSpaceDecayChannel*>(channel) != nullptr or
           dynamic_cast<const G4KL3DecayChannel*>(channel) != nullptr or
           dynamic_cast<const G4DalitzDecayChannel*>(channel) != nullptr or
           dynamic_cast<const G4NeutronBetaDecayChannel*>(channel) != nullptr or
           dynamic_cast<const G4PionRadiativeDecayChannel*>(channel) != nullptr or
           dynamic_cast<const G4MuonDecayChannel*>(channel) != nullptr or
           dynamic_cast<const G4TauLeptonicDecayChannel*>(channel) != nullptr;
}

auto TargetStateNames() -> std::unordered_set<std::string> {
    std::unordered_set<std::string> result;
    const auto generatedStates{PDGHadronDecayData::StateTable()};
    for (auto&& state : std::as_const(generatedStates)) {
        result.emplace(std::string{state.parentName});
    }
    const auto fixedStates{FixG4HadronDecayTableData::StateTable()};
    for (auto&& state : std::as_const(fixedStates)) {
        result.emplace(std::string{state.parentName});
    }
    return result;
}

auto FindMissingDaughterCandidate(const std::unordered_set<std::string>& targeted) -> std::optional<MissingDaughterCandidate> {
    std::unordered_map<std::string, std::unordered_set<std::string>> daughterParents;
    const auto collect{[&](const auto& states, const auto& channels) {
        const std::span<const ChannelData> channelSpan{channels};
        for (auto&& state : std::as_const(states)) {
            for (int i{}; i < state.channelCount; ++i) {
                const auto& channel{channelSpan[state.firstChannel + i]};
                for (int j{}; j < channel.daughterCount; ++j) {
                    daughterParents[std::string{channel.daughterName[j]}].emplace(state.parentName);
                }
            }
        }
    }};
    collect(PDGHadronDecayData::StateTable(), PDGHadronDecayData::ChannelTable());
    collect(FixG4HadronDecayTableData::StateTable(), FixG4HadronDecayTableData::ChannelTable());

    const auto tryStates{[&](const auto& states, const auto& channels) -> std::optional<MissingDaughterCandidate> {
        const std::span<const ChannelData> channelSpan{channels};
        for (auto&& state : std::as_const(states)) {
            for (int i{}; i < state.channelCount; ++i) {
                const auto& channel{channelSpan[state.firstChannel + i]};
                for (int j{}; j < channel.daughterCount; ++j) {
                    const std::string daughter{channel.daughterName[j]};
                    const auto entry{daughterParents.find(daughter)};
                    if (entry == daughterParents.end() or ssize(entry->second) != 1) {
                        continue;
                    }
                    if (targeted.contains(daughter)) {
                        continue;
                    }
                    if (FindDecayParticle(daughter) == nullptr) {
                        continue;
                    }
                    const auto& spinHadron{HadronDecayMakeSpinPhysics::MakeMuonSpinHadron()};
                    if (std::ranges::find(spinHadron, std::string_view{daughter}) != spinHadron.end()) {
                        continue;
                    }
                    return MissingDaughterCandidate{*entry->second.begin(), daughter};
                }
            }
        }
        return std::nullopt;
    }};
    if (auto candidate{tryStates(PDGHadronDecayData::StateTable(), PDGHadronDecayData::ChannelTable())}) {
        return candidate;
    }
    return tryStates(FixG4HadronDecayTableData::StateTable(), FixG4HadronDecayTableData::ChannelTable());
}

template<typename AStates, typename AChannels>
auto CheckHeaderTables(const AStates& states, const AChannels& channels, bool generated) -> bool {
    const std::span<const ChannelData> channelSpan{channels};
    const auto phaseSpaceMaxDaughters{HadronDecayDataCommon::PhaseSpaceMaxDaughters()};
    const auto shortLivedMaxDaughters{HadronDecayDataCommon::ShortLivedDecayMaxDaughters()};
    int primaryChannels{};
    int fallbackChannels{};
    for (auto&& state : std::as_const(states)) {
        const auto particle{FindDecayParticle(state.parentName)};
        if (not CheckCondition(particle != nullptr, fmt::format("missing state '{}'", state.parentName))) {
            return false;
        }
        if (not CheckCondition(particle->GetPDGEncoding() == state.pdgID,
                               fmt::format("state '{}' has PDG encoding {}, header expects {}", state.parentName, particle->GetPDGEncoding(), state.pdgID))) {
            return false;
        }
        if (not CheckCondition(static_cast<bool>(particle->IsShortLived()) == state.shortLived,
                               fmt::format("state '{}' has short-lived flag {}, header expects {}", state.parentName,
                                           particle->IsShortLived() ? "true" : "false", state.shortLived ? "true" : "false"))) {
            return false;
        }
        const auto table{particle->GetDecayTable()};
        if (not CheckCondition(table != nullptr, fmt::format("state '{}' has no decay table", state.parentName))) {
            return false;
        }
        if (not CheckCondition(table->entries() == state.channelCount,
                               fmt::format("state '{}' has {} channels, expected {}", state.parentName, table->entries(), state.channelCount))) {
            return false;
        }
        if (not CheckCondition(state.firstChannel >= 0 and state.channelCount > 0 and state.firstChannel + state.channelCount <= ssize(channelSpan),
                               fmt::format("state '{}' has channel range [{}, {}) outside the header table", state.parentName, state.firstChannel, state.firstChannel + state.channelCount))) {
            return false;
        }
        const auto daughterLimit{state.shortLived ? shortLivedMaxDaughters : phaseSpaceMaxDaughters};
        for (int i{}; i < state.channelCount; ++i) {
            const auto& expected{channelSpan[state.firstChannel + i]};
            const auto typeOK{generated ? (expected.channelType == ChannelType::Physical or expected.channelType == ChannelType::TechnicalFallback) : (expected.channelType == ChannelType::FromG4Default or expected.channelType == ChannelType::TechnicalFallback)};
            if (not CheckCondition(typeOK, fmt::format("state '{}' channel {} has channel type inconsistent with its {} header", state.parentName, i,
                                                       generated ? "generated" : "fixed-G4-default"))) {
                return false;
            }
            if (expected.channelType == ChannelType::TechnicalFallback) {
                ++fallbackChannels;
            } else {
                ++primaryChannels;
            }
            if (not CheckCondition(expected.daughterCount >= 1 and expected.daughterCount <= daughterLimit,
                                   fmt::format("state '{}' channel {} has {} daughters, outside the {} daughter limit of {}", state.parentName, i, expected.daughterCount,
                                               state.shortLived ? "short-lived" : "phase-space", daughterLimit))) {
                return false;
            }
            if (expected.channelClass != ChannelClass::PhaseSpace and
                not CheckCondition(expected.daughterCount == 3,
                                   fmt::format("state '{}' channel {} is a '{}' channel but has {} daughters, expected 3", state.parentName, i,
                                               ChannelClassName(expected.channelClass), expected.daughterCount))) {
                return false;
            }
            const auto channel{table->GetDecayChannel(i)};
            if (not CheckCondition(channel != nullptr, fmt::format("state '{}' channel {} is null", state.parentName, i))) {
                return false;
            }
            if (not CheckCondition(ChannelClassMatches(expected.channelClass, channel),
                                   fmt::format("state '{}' channel {} is not the '{}' channel class", state.parentName, i, ChannelClassName(expected.channelClass)))) {
                return false;
            }
            if (not CheckCondition(std::abs(channel->GetBR() - expected.branchingRatio) <= 1e-12,
                                   fmt::format("state '{}' channel {} BR {:.17g} != header {:.17g}", state.parentName, i, channel->GetBR(), expected.branchingRatio))) {
                return false;
            }
            if (not CheckCondition(channel->GetNumberOfDaughters() == expected.daughterCount,
                                   fmt::format("state '{}' channel {} daughter count mismatch", state.parentName, i))) {
                return false;
            }
            for (int j{}; j < expected.daughterCount; ++j) {
                if (not CheckCondition(channel->GetDaughterName(j) == expected.daughterName[j],
                                       fmt::format("state '{}' channel {} daughter {} '{}' != header '{}'", state.parentName, i, j, channel->GetDaughterName(j), expected.daughterName[j]))) {
                    return false;
                }
            }
        }
    }
    const auto expectedPrimary{generated ? 4073 : 311};
    const auto expectedFallback{generated ? 27 : 21};
    return CheckCondition(primaryChannels == expectedPrimary and fallbackChannels == expectedFallback,
                          fmt::format("{} header channel type counts are {} primary + {} fallback, expected {} + {}",
                                      generated ? "generated" : "fixed-G4-default", primaryChannels, fallbackChannels, expectedPrimary, expectedFallback));
}

auto CountDecayIntegrity(int expectedTables) -> bool {
    const auto table{G4ParticleTable::GetParticleTable()};
    const auto iterator{table->GetIterator()};
    iterator->reset();
    const auto dynamicMassFloorFactor{HadronDecayDataCommon::DynamicMassFloorFactor()};
    const auto shortLivedMaxDaughters{HadronDecayDataCommon::ShortLivedDecayMaxDaughters()};
    int tables{};
    int noOpenNominal{};
    int noOpenFloor{};
    int shortLivedLimitViolations{};
    int unknownClasses{};
    while ((*iterator)()) {
        const auto particle{iterator->value()};
        if (particle == nullptr) {
            continue;
        }
        const auto decay{particle->GetDecayTable()};
        if (decay == nullptr) {
            continue;
        }
        ++tables;
        const std::string_view type{particle->GetParticleType()};
        if (type != "meson" and type != "baryon") {
            continue;
        }
        const auto nominal{particle->GetPDGMass()};
        const auto floor{std::max(0.0, nominal - dynamicMassFloorFactor * particle->GetPDGWidth())};
        bool openNominal{};
        bool openFloor{};
        bool limitViolation{};
        bool unknownClass{};
        for (int i{}; i < decay->entries(); ++i) {
            const auto channel{decay->GetDecayChannel(i)};
            if (channel == nullptr) {
                unknownClass = true;
                continue;
            }
            if (particle->IsShortLived() and channel->GetNumberOfDaughters() > shortLivedMaxDaughters) {
                limitViolation = true;
            }
            if (not KnownChannelClass(channel)) {
                unknownClass = true;
            }
            const auto br{channel->GetBR()};
            if (br > 0 and channel->IsOKWithParentMass(nominal)) {
                openNominal = true;
            }
            if (br > 0 and channel->IsOKWithParentMass(floor)) {
                openFloor = true;
            }
        }
        if (not openNominal) {
            ++noOpenNominal;
        }
        if (not openFloor) {
            ++noOpenFloor;
        }
        if (limitViolation) {
            ++shortLivedLimitViolations;
        }
        if (unknownClass) {
            ++unknownClasses;
        }
    }
    return CheckCondition(tables == expectedTables, fmt::format("live table count {} != expected {}", tables, expectedTables)) and
           CheckCondition(noOpenNominal == 0, fmt::format("{} live hadron table(s) have no open channel at nominal mass", noOpenNominal)) and
           CheckCondition(noOpenFloor == 0, fmt::format("{} live hadron table(s) have no open channel at the dynamic floor", noOpenFloor)) and
           CheckCondition(shortLivedLimitViolations == 0, fmt::format("{} live short-lived table(s) exceed the short-lived daughter limit of {}", shortLivedLimitViolations, shortLivedMaxDaughters)) and
           CheckCondition(unknownClasses == 0, fmt::format("{} live hadron table(s) contain unknown channel classes", unknownClasses));
}

auto FindSpinProcess(G4ParticleDefinition* particle) -> HadronDecayMakeSpin* {
    if (particle == nullptr or particle->GetProcessManager() == nullptr) {
        return nullptr;
    }
    const auto processes{particle->GetProcessManager()->GetProcessList()};
    const auto nProcess{static_cast<int>(processes->entries())};
    for (int i{}; i < nProcess; ++i) {
        if (auto spin{dynamic_cast<HadronDecayMakeSpin*>((*processes)[i])}) {
            return spin;
        }
    }
    return nullptr;
}

auto CountDecayProcesses(G4ParticleDefinition* particle) -> int {
    if (particle == nullptr or particle->GetProcessManager() == nullptr) {
        return 0;
    }
    const auto processes{particle->GetProcessManager()->GetProcessList()};
    const auto nProcess{static_cast<int>(processes->entries())};
    int count{};
    for (int i{}; i < nProcess; ++i) {
        if ((*processes)[i]->GetProcessName() == "Decay") {
            ++count;
        }
    }
    return count;
}

auto DecayOnce(HadronDecayMakeSpin& process, G4ParticleDefinition* particle, double mass) -> G4VParticleChange* {
    const auto dynamic{
        new G4DynamicParticle{particle, G4ThreeVector{0, 0, 1}, 0.0, mass}
    };
    G4Track track{dynamic, 0.0, G4ThreeVector{}};
    track.SetTrackStatus(fAlive);
    G4Step step{};
    step.SetStepLength(0.0);
    step.GetPreStepPoint()->SetGlobalTime(0.0);
    step.GetPostStepPoint()->SetGlobalTime(0.0);
    track.SetStep(&step);
    return process.PostStepDoIt(track, step);
}

} // namespace TestHadronDecaySection

} // namespace

TestHadronDecay::TestHadronDecay() :
    TestHadronDecay{"TestHadronDecay", "Test the generated hadron decay tables and spin physics with FTFP_BERT.", "FTFP_BERT"} {}

TestHadronDecay::TestHadronDecay(std::string name, std::string description, std::string physicsList) :
    Subprogram{std::move(name), std::move(description)},
    fPhysicsList{std::move(physicsList)} {}

auto TestHadronDecay::Main(int argc, char* argv[]) const -> int {
    Mustard::CLI::BasicCLI<> cli;
    Mustard::Env::MPIEnv env{argc, argv, cli};
    const auto testName{Name()};

    using namespace TestHadronDecaySection;

    G4HadronicParameters::Instance()->SetEnableBCParticles(true);
    G4RunManager runManager{};
    runManager.SetVerboseLevel(0);
    G4PhysListFactory factory{};
    const auto physicsList{factory.GetReferencePhysList(G4String{fPhysicsList})};
    if (not CheckCondition(physicsList != nullptr, fmt::format("cannot build physics list '{}'", fPhysicsList))) {
        return EXIT_FAILURE;
    }
    runManager.SetUserInitialization(physicsList);
    physicsList->ConstructParticle();
    if (not CheckCondition(G4HadronicParameters::Instance()->EnableBCParticles(), "Bc particle construction must be enabled")) {
        return EXIT_FAILURE;
    }

    if (not CheckCondition(PDGHadronDecayData::StateCount() == 308 and PDGHadronDecayData::ChannelCount() == 4100,
                           fmt::format("generated header has {}/{} states/channels, expected 308/4100", PDGHadronDecayData::StateCount(), PDGHadronDecayData::ChannelCount())) or
        not CheckCondition(FixG4HadronDecayTableData::StateCount() == 56 and FixG4HadronDecayTableData::ChannelCount() == 332,
                           fmt::format("fixed G4-default header has {}/{} states/channels, expected 56/332", FixG4HadronDecayTableData::StateCount(), FixG4HadronDecayTableData::ChannelCount()))) {
        return EXIT_FAILURE;
    }
    const auto targeted{TargetStateNames()};
    if (not CheckCondition(ssize(targeted) == 364, fmt::format("expected 364 targeted states, found {}", ssize(targeted)))) {
        return EXIT_FAILURE;
    }

    const auto baseline{SnapshotDecayTables()};
    int untouchedBaseline{};
    for (auto&& [name, _1] : std::as_const(baseline)) {
        if (not targeted.contains(name)) {
            ++untouchedBaseline;
        }
    }
    int missingTargeted{};
    for (auto&& name : std::as_const(targeted)) {
        if (not baseline.contains(name)) {
            ++missingTargeted;
        }
    }
    if (not CheckCondition(ssize(baseline) == 389, fmt::format("expected 389 baseline tables before the Bc-first build, found {}", ssize(baseline))) or
        not CheckCondition(untouchedBaseline == 58, fmt::format("expected 58 untouched G4-default tables in the baseline, found {}", untouchedBaseline)) or
        not CheckCondition(missingTargeted == 33, fmt::format("expected 33 targeted states without a baseline table, found {}", missingTargeted))) {
        return EXIT_FAILURE;
    }
    const auto expectedOriginals{ssize(baseline) + missingTargeted};
    const auto expectedLiveTables{ssize(targeted) + untouchedBaseline};
    if (not CheckCondition(expectedOriginals == 422 and expectedLiveTables == 422,
                           fmt::format("expected 422 tables before and after install, got {} and {}", expectedOriginals, expectedLiveTables))) {
        return EXIT_FAILURE;
    }

    const auto bcPlus{FindDecayParticle("Bc+")};
    const auto bcMinus{FindDecayParticle("Bc-")};
    if (not CheckCondition(bcPlus != nullptr and bcMinus != nullptr, "Bc particles are not defined before install") or
        not CheckCondition(bcPlus->GetDecayTable() == nullptr and bcMinus->GetDecayTable() == nullptr,
                           "Bc tables must be absent before the installer builds them")) {
        return EXIT_FAILURE;
    }

    HadronDecayPhysics hadronDecay{0};
    const auto ui{G4UImanager::GetUIpointer()};
    // PreInit disable before the installer builds: the tables must still be built,
    // and the originals must remain live until an Idle enable.
    if (not CheckCondition(ui != nullptr and ui->ApplyCommand("/Mustard/Physics/HadronDecay/Enable false") == 0,
                           "UI PreInit Enable false failed")) {
        return EXIT_FAILURE;
    }
    hadronDecay.ConstructParticle();
    const auto originals{SnapshotDecayTables()};
    if (not CheckCondition(ssize(originals) == expectedOriginals,
                           fmt::format("disabled install left {} live tables, expected {}", ssize(originals), expectedOriginals))) {
        return EXIT_FAILURE;
    }
    for (auto&& [name, snapshot] : std::as_const(baseline)) {
        const auto iterator{originals.find(name)};
        if (not CheckCondition(iterator != originals.end() and iterator->second.pointer == snapshot.pointer and iterator->second.fingerprint == snapshot.fingerprint,
                               fmt::format("disabled install changed the original table of '{}'", name))) {
            return EXIT_FAILURE;
        }
    }
    if (not CheckCondition(originals.contains("Bc+") and originals.contains("Bc-"),
                           "the installer did not build Bc+/- originals before recording them") or
        not CheckCondition(originals.at("Bc+").entries == 1 and originals.at("Bc-").entries == 1,
                           fmt::format("Bc originals have {} and {} channels, expected one G4 default channel each",
                                       originals.at("Bc+").entries, originals.at("Bc-").entries))) {
        return EXIT_FAILURE;
    }
    for (auto&& name : std::as_const(targeted)) {
        if (not CheckCondition(originals.contains(name), fmt::format("no original table was recorded for targeted state '{}'", name))) {
            return EXIT_FAILURE;
        }
        if (not baseline.contains(name)) {
            if (not CheckCondition(originals.at(name).entries == 1,
                                   fmt::format("installer-built original table for '{}' has {} channels, expected one G4 default channel", name, originals.at(name).entries))) {
                return EXIT_FAILURE;
            }
        }
    }

    if (not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/Enable true") == 0, "UI Idle Enable true failed")) {
        return EXIT_FAILURE;
    }
    const auto installed{SnapshotDecayTables()};
    if (not CheckCondition(ssize(installed) == expectedLiveTables,
                           fmt::format("enabled install left {} live tables, expected {}", ssize(installed), expectedLiveTables))) {
        return EXIT_FAILURE;
    }
    for (auto&& name : std::as_const(targeted)) {
        if (not CheckCondition(installed.contains(name), fmt::format("enabled install did not produce a table for target '{}'", name))) {
            return EXIT_FAILURE;
        }
        if (not CheckCondition(installed.at(name).pointer != originals.at(name).pointer,
                               fmt::format("targeted table '{}' was not replaced", name))) {
            return EXIT_FAILURE;
        }
    }
    for (auto&& [name, snapshot] : std::as_const(baseline)) {
        if (not targeted.contains(name)) {
            if (not CheckCondition(installed.contains(name) and installed.at(name).pointer == snapshot.pointer and installed.at(name).fingerprint == snapshot.fingerprint,
                                   fmt::format("untouched G4-default table '{}' changed", name))) {
                return EXIT_FAILURE;
            }
        }
    }
    if (not CheckCondition(installed.at("Bc+").pointer != originals.at("Bc+").pointer and installed.at("Bc-").pointer != originals.at("Bc-").pointer,
                           "Bc tables were not replaced by the installer") or
        not CheckCondition(installed.at("Bc+").entries != originals.at("Bc+").entries and installed.at("Bc-").entries != originals.at("Bc-").entries,
                           "Bc tables kept the single-channel G4 default content after install")) {
        return EXIT_FAILURE;
    }
    if (not CheckHeaderTables(PDGHadronDecayData::StateTable(), PDGHadronDecayData::ChannelTable(), true) or
        not CheckHeaderTables(FixG4HadronDecayTableData::StateTable(), FixG4HadronDecayTableData::ChannelTable(), false)) {
        return EXIT_FAILURE;
    }
    if (not CountDecayIntegrity(static_cast<int>(expectedLiveTables))) {
        return EXIT_FAILURE;
    }

    // Disable/restore and enable/reinstall cycles.
    for (int cycle{}; cycle < 2; ++cycle) {
        hadronDecay.Enable(false);
        const auto restored{SnapshotDecayTables()};
        if (not CheckDecayTableSnapshot(restored, originals, true, fmt::format("restore cycle {}", cycle))) {
            return EXIT_FAILURE;
        }
        hadronDecay.Enable(true);
        const auto reinstalled{SnapshotDecayTables()};
        if (not CheckDecayTableSnapshot(reinstalled, installed, false, fmt::format("re-enable cycle {}", cycle))) {
            return EXIT_FAILURE;
        }
    }

    if (not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/Status") == 0, "UI Status failed") or
        not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/Version") == 0, "UI Version failed") or
        not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/Dump") == 0, "UI Dump failed") or
        not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/Enable false") == 0, "UI Enable false failed")) {
        return EXIT_FAILURE;
    }
    if (not CheckDecayTableSnapshot(SnapshotDecayTables(), originals, true, "UI disable restore")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/Enable") == 0, "UI Enable (default) failed")) {
        return EXIT_FAILURE;
    }
    if (not CheckDecayTableSnapshot(SnapshotDecayTables(), installed, false, "UI default enable reinstall")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(ui->ApplyCommand("/Mustard/Physics/PDGHadronDecay/LightStatus") != 0,
                           "retired PDGHadronDecay command was accepted") or
        not CheckCondition(ui->ApplyCommand("/Mustard/Physics/HadronDecay/LightStatus") != 0,
                           "retired WIP Light/Heavy command was accepted")) {
        return EXIT_FAILURE;
    }

    // Spin stage: give the 12 spin hadrons a process manager, then let
    // HadronDecayMakeSpinPhysics replace only their Decay processes.
    const auto& spinHadron{HadronDecayMakeSpinPhysics::MakeMuonSpinHadron()};
    for (auto&& name : std::as_const(spinHadron)) {
        const auto particle{FindDecayParticle(name)};
        if (particle != nullptr and particle->GetProcessManager() == nullptr) {
            const auto manager{new G4ProcessManager{particle}};
            particle->SetProcessManager(manager);
            if (particle->GetMasterProcessManager() == nullptr) {
                particle->SetMasterProcessManager(manager);
            }
        }
    }
    HadronDecayMakeSpinPhysics spinPhysics{0};
    if (not CheckCondition(ssize(spinHadron) == 12, fmt::format("spin hadron list has {} entries, expected 12", ssize(spinHadron)))) {
        return EXIT_FAILURE;
    }
    const auto piPlus{FindDecayParticle("pi+")};
    const auto piMinus{FindDecayParticle("pi-")};
    const auto proton{FindDecayParticle("proton")};
    if (not CheckCondition(piPlus != nullptr and piMinus != nullptr and proton != nullptr, "pi+, pi-, or proton is not defined") or
        not CheckCondition(HadronDecayMakeSpinPhysics::HadronCanMakeMuonSpin(*piPlus) and not HadronDecayMakeSpinPhysics::HadronCanMakeMuonSpin(*proton),
                           "HadronCanMakeMuonSpin predicate is wrong")) {
        return EXIT_FAILURE;
    }
    spinPhysics.ConstructParticle();
    spinPhysics.ConstructProcess();
    HadronDecayMakeSpin* piPlusProcess{};
    HadronDecayMakeSpin* piMinusProcess{};
    HadronDecayMakeSpin* dPlusProcess{};
    for (auto&& name : std::as_const(spinHadron)) {
        const auto particle{FindDecayParticle(name)};
        if (not CheckCondition(particle != nullptr, fmt::format("spin hadron '{}' missing", name)) or
            not CheckCondition(HadronDecayMakeSpinPhysics::HadronCanMakeMuonSpin(*particle), fmt::format("HadronCanMakeMuonSpin rejects spin hadron '{}'", name))) {
            return EXIT_FAILURE;
        }
        const auto process{FindSpinProcess(particle)};
        if (not CheckCondition(CountDecayProcesses(particle) == 1 and process != nullptr,
                               fmt::format("hadron '{}' does not have exactly one HadronDecayMakeSpin Decay process", name)) or
            not CheckCondition(process->GetProcessSubType() == static_cast<int>(DECAY_PionMakeSpin),
                               fmt::format("hadron '{}' has wrong spin process subtype", name))) {
            return EXIT_FAILURE;
        }
        if (name == "pi+") {
            piPlusProcess = process;
        } else if (name == "pi-") {
            piMinusProcess = process;
        } else if (name == "D+") {
            dPlusProcess = process;
        }
    }
    const auto dPlus{FindDecayParticle("D+")};
    if (not CheckCondition(piPlusProcess != nullptr and piMinusProcess != nullptr and dPlusProcess != nullptr and dPlus != nullptr,
                           "missing pi+/pi-/D+ spin setup")) {
        return EXIT_FAILURE;
    }

    const auto expectedPolarization = [](const G4Track* muon, const G4Track* neutrino, const G4ParticleDefinition* parent) {
        const auto parentMass{parent->GetPDGMass()};
        const auto muonMass{muon->GetDefinition()->GetPDGMass()};
        const auto pMu{muon->GetMomentum()};
        const auto pNu{neutrino->GetMomentum()};
        const auto eMu{muon->GetTotalEnergy()};
        const auto eNu{neutrino->GetTotalEnergy()};
        auto first{pMu};
        first *= pMu.dot(pNu) / (eMu + muonMass) - eNu;
        auto second{pNu};
        second *= muonMass;
        auto spin{2 / (parentMass * parentMass - muonMass * muonMass) * (first + second)};
        if (parent->GetPDGCharge() < 0) {
            spin = -spin;
        }
        return spin.unit();
    };
    const auto testPionPolarization = [&](G4ParticleDefinition* particle, HadronDecayMakeSpin* process, bool positive) -> bool {
        int checked{};
        const G4ParticleDefinition* muonDefinition{positive ? static_cast<G4ParticleDefinition*>(G4MuonPlus::Definition()) : static_cast<G4ParticleDefinition*>(G4MuonMinus::Definition())};
        const G4ParticleDefinition* neutrinoDefinition{positive ? static_cast<G4ParticleDefinition*>(G4NeutrinoMu::Definition()) : static_cast<G4ParticleDefinition*>(G4AntiNeutrinoMu::Definition())};
        for (int i{}; i < 200; ++i) {
            const auto change{DecayOnce(*process, particle, particle->GetPDGMass())};
            if (not CheckCondition(change != nullptr and change->GetTrackStatus() == fStopAndKill,
                                   fmt::format("{} decay did not kill the parent", particle->GetParticleName()))) {
                return false;
            }
            G4Track* muon{};
            G4Track* neutrino{};
            for (int j{}; j < change->GetNumberOfSecondaries(); ++j) {
                const auto secondary{change->GetSecondary(j)};
                if (secondary->GetDefinition() == muonDefinition) {
                    muon = secondary;
                } else if (secondary->GetDefinition() == neutrinoDefinition) {
                    neutrino = secondary;
                }
            }
            if (muon == nullptr or neutrino == nullptr) {
                continue;
            }
            const auto expected{expectedPolarization(muon, neutrino, particle)};
            if (not CheckCondition(std::abs(muon->GetPolarization().dot(expected) - 1.0) < 1e-9,
                                   fmt::format("{} spin polarization does not match the pion formula", particle->GetParticleName()))) {
                return false;
            }
            ++checked;
        }
        Mustard::MasterPrintLn("{}: {} two-body muon polarization checked on {} events.", testName, particle->GetParticleName(), checked);
        return CheckCondition(checked > 0, fmt::format("no {} -> mu nu polarization event", particle->GetParticleName()));
    };
    if (not testPionPolarization(piPlus, piPlusProcess, true) or not testPionPolarization(piMinus, piMinusProcess, false)) {
        return EXIT_FAILURE;
    }

    // More than two daughters: HadronDecayMakeSpin must keep the default zero polarization.
    int multiBodyMuonEvents{};
    for (int i{}; i < 300; ++i) {
        const auto change{DecayOnce(*dPlusProcess, dPlus, dPlus->GetPDGMass())};
        if (not CheckCondition(change != nullptr and change->GetTrackStatus() == fStopAndKill,
                               "D+ spin decay did not kill the parent")) {
            return EXIT_FAILURE;
        }
        if (change->GetNumberOfSecondaries() <= 2) {
            continue;
        }
        for (int j{}; j < change->GetNumberOfSecondaries(); ++j) {
            const auto secondary{change->GetSecondary(j)};
            const std::string_view name{secondary->GetDefinition()->GetParticleName()};
            if (name == "mu+" or name == "mu-") {
                if (not CheckCondition(secondary->GetPolarization().mag() < 1e-12,
                                       "a >2-daughter spin decay set a nonzero muon polarization")) {
                    return EXIT_FAILURE;
                }
                ++multiBodyMuonEvents;
            }
        }
    }
    if (not CheckCondition(multiBodyMuonEvents > 0, "no >2-daughter D+ decay with a muon was sampled")) {
        return EXIT_FAILURE;
    }
    Mustard::MasterPrintLn("{}: >2-daughter D+ decays with zero muon polarization checked: {}.", testName, multiBodyMuonEvents);

    // Missing-daughter stage: remove a daughter unique to one target parent and
    // verify that an isolated installer skips the whole parent, keeps its table,
    // warns, and restores the other tables.
    const auto candidate{FindMissingDaughterCandidate(targeted)};
    if (not CheckCondition(candidate.has_value(), "could not find a header daughter unique to one target parent")) {
        return EXIT_FAILURE;
    }
    const auto parentName{candidate->parent};
    const auto daughterName{candidate->daughter};
    Mustard::MasterPrintLn("{}: missing-daughter test removes '{}' and expects whole-parent skip of '{}'.", testName, daughterName, parentName);
    const auto stateManager{G4StateManager::GetStateManager()};
    if (not CheckCondition(stateManager != nullptr and stateManager->GetCurrentState() == G4State_PreInit,
                           "missing-daughter test requires the Geant4 PreInit state")) {
        return EXIT_FAILURE;
    }
    const auto beforeIsolated{SnapshotDecayTables()};
    if (not CheckDecayTableSnapshot(beforeIsolated, installed, true, "before missing-daughter install")) {
        return EXIT_FAILURE;
    }
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    const auto entriesBefore{particleTable->entries()};
    const auto daughterParticle{FindDecayParticle(daughterName)};
    if (not CheckCondition(daughterParticle != nullptr, fmt::format("missing-daughter candidate '{}' is not defined", daughterName))) {
        return EXIT_FAILURE;
    }
    const auto daughterHadDecayTable{daughterParticle->GetDecayTable() != nullptr};
    const auto removedDecayTableCount{daughterHadDecayTable ? 1 : 0};
    const auto expectedAfterTables{ssize(beforeIsolated) - removedDecayTableCount};
    Mustard::MasterPrintLn("{}: missing-daughter test removes '{}' from the particle table (own decay table {}; expected live tables after the isolated install {}).",
                           testName, daughterName, daughterHadDecayTable ? "present" : "absent", expectedAfterTables);
    const auto removed{particleTable->Remove(daughterParticle)};
    if (not CheckCondition(removed == daughterParticle and FindDecayParticle(daughterName) == nullptr and particleTable->entries() == entriesBefore - 1,
                           fmt::format("G4ParticleTable::Remove could not remove '{}'", daughterName))) {
        return EXIT_FAILURE;
    }

    const auto previousHandler{stateManager->GetExceptionHandler()};
    WarningRecorder warningRecorder{};
    HadronDecayInstaller isolatedInstaller{};
    isolatedInstaller.Install();
    stateManager->SetExceptionHandler(previousHandler);
    const auto afterIsolated{SnapshotDecayTables()};
    isolatedInstaller.Status();

    int warningCount{};
    bool skippedStateWarning{};
    bool nonWarning{};
    for (auto&& entry : warningRecorder.Entries()) {
        if (entry.severity == JustWarning) {
            ++warningCount;
            if (entry.description.find("Skipped 1 expected state(s)") != std::string::npos) {
                skippedStateWarning = true;
            }
        } else {
            nonWarning = true;
        }
    }
    if (not CheckCondition(not nonWarning, "isolated installer emitted a non-warning exception") or
        not CheckCondition(warningCount == 1 and skippedStateWarning,
                           fmt::format("isolated installer emitted {} warning(s), expected one skipped-state warning", warningCount)) or
        not CheckCondition(isolatedInstaller.Installed(), "isolated installer did not install its tables")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(ssize(afterIsolated) == expectedAfterTables,
                           fmt::format("missing-daughter install left {} live tables, expected {}", ssize(afterIsolated), expectedAfterTables)) or
        (daughterHadDecayTable and not CheckCondition(not afterIsolated.contains(daughterName),
                                                      fmt::format("removed particle '{}' still has a live decay table", daughterName))) or
        not CheckCondition(afterIsolated.contains(parentName) and afterIsolated.at(parentName).pointer == beforeIsolated.at(parentName).pointer and
                               afterIsolated.at(parentName).fingerprint == beforeIsolated.at(parentName).fingerprint,
                           fmt::format("missing-daughter install changed the skipped parent '{}'", parentName))) {
        return EXIT_FAILURE;
    }
    int replacedTargets{};
    for (auto&& name : std::as_const(targeted)) {
        if (name == parentName) {
            continue;
        }
        if (not CheckCondition(afterIsolated.contains(name), fmt::format("missing-daughter install dropped target '{}'", name)) or
            not CheckCondition(afterIsolated.at(name).pointer != beforeIsolated.at(name).pointer,
                               fmt::format("missing-daughter install did not replace other target '{}'", name)) or
            not CheckCondition(afterIsolated.at(name).fingerprint == beforeIsolated.at(name).fingerprint,
                               fmt::format("missing-daughter install changed the rebuilt table of '{}'", name))) {
            return EXIT_FAILURE;
        }
        ++replacedTargets;
    }
    int isolatedUntouched{};
    for (auto&& [name, snapshot] : std::as_const(beforeIsolated)) {
        if (not targeted.contains(name)) {
            if (daughterHadDecayTable and name == daughterName) {
                continue;
            }
            if (not CheckCondition(afterIsolated.contains(name) and afterIsolated.at(name).pointer == snapshot.pointer and afterIsolated.at(name).fingerprint == snapshot.fingerprint,
                                   fmt::format("missing-daughter install changed untouched table '{}'", name))) {
                return EXIT_FAILURE;
            }
            ++isolatedUntouched;
        }
    }
    const auto expectedReplacedTargets{ssize(targeted) - 1};
    const auto expectedIsolatedUntouched{untouchedBaseline - removedDecayTableCount};
    if (not CheckCondition(replacedTargets == expectedReplacedTargets and isolatedUntouched == expectedIsolatedUntouched,
                           fmt::format("missing-daughter install replaced {} targets and left {} untouched tables, expected {} and {}",
                                       replacedTargets, isolatedUntouched, expectedReplacedTargets, expectedIsolatedUntouched))) {
        return EXIT_FAILURE;
    }

    isolatedInstaller.Enable(false);
    if (not CheckCondition(not isolatedInstaller.Installed(), "isolated installer did not restore its originals")) {
        return EXIT_FAILURE;
    }
    const auto restoredWithoutDaughter{SnapshotDecayTables()};
    if (not CheckCondition(ssize(restoredWithoutDaughter) == expectedAfterTables,
                           fmt::format("isolated disable left {} live tables, expected {}", ssize(restoredWithoutDaughter), expectedAfterTables))) {
        return EXIT_FAILURE;
    }
    const auto reinserted{particleTable->Insert(daughterParticle)};
    if (not CheckCondition(reinserted == daughterParticle and FindDecayParticle(daughterName) == daughterParticle and particleTable->entries() == entriesBefore,
                           fmt::format("G4ParticleTable::Insert could not restore '{}'", daughterName))) {
        return EXIT_FAILURE;
    }
    if (not CheckDecayTableSnapshot(SnapshotDecayTables(), beforeIsolated, true, "after missing-daughter restore")) {
        return EXIT_FAILURE;
    }

    Mustard::MasterPrintLn("{}: baseline tables {}; installer originals {} ({} created by the Bc-first build; Bc+ and Bc- originals have {} and {} channels); "
                           "generated states {}; fixed G4-default states {}; untouched G4-default tables {}.",
                           testName, ssize(baseline), ssize(originals), missingTargeted,
                           originals.at("Bc+").entries, originals.at("Bc-").entries,
                           PDGHadronDecayData::StateCount(), FixG4HadronDecayTableData::StateCount(), untouchedBaseline);
    Mustard::MasterPrintLn("{}: {} tables verified; PreInit-disable/Idle-enable lifecycle, four UI commands, Bc-first build, "
                           "missing-daughter whole-parent skip, 12 spin hadrons and polarization checks passed.",
                           testName, fPhysicsList);
    return EXIT_SUCCESS;
}

} // namespace Mustard::Testing
