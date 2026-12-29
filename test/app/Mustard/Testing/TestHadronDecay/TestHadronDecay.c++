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

#include "Mustard/CLI/MonteCarloCLI.h++"
#include "Mustard/Env/MPIMonteCarloEnv.h++"
#include "Mustard/Geant4X/Decay/HadronDecayMakeSpin.h++"
#include "Mustard/Geant4X/DecayChannel/PhaseSpaceDecayChannel.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/FixedG4HadronDecayTableData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/PDGHadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayInstaller.h++"
#include "Mustard/Geant4X/Physics/HadronDecayMakeSpinPhysics.h++"
#include "Mustard/Geant4X/Physics/HadronDecayPhysics.h++"
#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/IO/Print.h++"
#include "Mustard/Math/Random/Distribution/BreitWigner.h++"
#include "Mustard/Math/Random/RandomNumberDistribution.h++"
#include "Mustard/Testing/TestHadronDecay/TestHadronDecay.h++"

#include "G4AntiNeutrinoMu.hh"
#include "G4ApplicationState.hh"
#include "G4DalitzDecayChannel.hh"
#include "G4DecayProcessType.hh"
#include "G4DecayProducts.hh"
#include "G4DecayTable.hh"
#include "G4DynamicParticle.hh"
#include "G4HadronicParameters.hh"
#include "G4KL3DecayChannel.hh"
#include "G4LorentzVector.hh"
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
#include "G4ThreeVector.hh"
#include "G4TouchableHandle.hh"
#include "G4TouchableHistory.hh"
#include "G4Track.hh"
#include "G4UImanager.hh"
#include "G4VDecayChannel.hh"
#include "G4VExceptionHandler.hh"
#include "G4VModularPhysicsList.hh"
#include "G4VParticleChange.hh"

#include "muc/numeric"

#include "fmt/format.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <limits>
#include <memory>
#include <optional>
#include <source_location>
#include <span>
#include <sstream>
#include <stdexcept>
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
using Mustard::Geant4X::PhaseSpaceDecayChannel;
using Mustard::Geant4X::Decay::HadronDecayMakeSpin;
using Mustard::Geant4X::Physics::FixedG4HadronDecayTableData;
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

    auto Notify(const char* originOfException, const char* exceptionCode, G4ExceptionSeverity severity, const char* description) -> bool override {
        fEntries.push_back({originOfException != nullptr ? originOfException : "",
                            exceptionCode != nullptr ? exceptionCode : "",
                            severity,
                            description != nullptr ? description : ""});
        return false;
    }
    auto Entries() const -> const auto& { return fEntries; }
    auto Clear() -> void { fEntries.clear(); }

private:
    std::vector<Entry> fEntries;
};

/// @brief RAII guard that installs a WarningRecorder as the Geant4 exception
///        handler and restores the previous handler on scope exit.
/// @note The G4VExceptionHandler base constructor registers the recorder with
///       G4StateManager immediately, so the previous handler is captured before
///       the recorder member is constructed.  This keeps the restored handler
///       valid after the recorder is destroyed.
class ScopedExceptionRecorder {
public:
    ScopedExceptionRecorder() :
        fPrevious{G4StateManager::GetStateManager()->GetExceptionHandler()},
        fRecorder{} {
        G4StateManager::GetStateManager()->SetExceptionHandler(&fRecorder);
    }
    ~ScopedExceptionRecorder() {
        G4StateManager::GetStateManager()->SetExceptionHandler(fPrevious);
    }
    ScopedExceptionRecorder(const ScopedExceptionRecorder&) = delete;
    auto operator=(const ScopedExceptionRecorder&) -> ScopedExceptionRecorder& = delete;

    auto Entries() const -> const auto& { return fRecorder.Entries(); }
    auto Clear() -> void { fRecorder.Clear(); }

private:
    G4VExceptionHandler* fPrevious;
    WarningRecorder fRecorder;
};

template<typename AAction>
auto RecordExceptions(AAction&& action) -> std::vector<WarningRecorder::Entry> {
    ScopedExceptionRecorder recorder{};
    action();
    return recorder.Entries();
}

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
        PrintError(fmt::format("Check failed: {}{}", message, message.ends_with('.') ? "" : "."), location);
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

auto ChannelClassMatches(ChannelClass expected, const G4VDecayChannel& channel) -> bool {
    switch (expected) {
    case ChannelClass::PhaseSpace:
        return dynamic_cast<const PhaseSpaceDecayChannel*>(&channel) != nullptr;
    case ChannelClass::KL3:
        return dynamic_cast<const G4KL3DecayChannel*>(&channel) != nullptr;
    case ChannelClass::Dalitz:
        return dynamic_cast<const G4DalitzDecayChannel*>(&channel) != nullptr;
    case ChannelClass::NeutronBeta:
        return dynamic_cast<const G4NeutronBetaDecayChannel*>(&channel) != nullptr;
    case ChannelClass::PionRadiative:
        return dynamic_cast<const G4PionRadiativeDecayChannel*>(&channel) != nullptr;
    }
    return false;
}

auto KnownChannelClass(const G4VDecayChannel& channel) -> bool {
    // Untouched Geant4-default tables can still hold native G4 phase-space channels.
    return dynamic_cast<const PhaseSpaceDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4PhaseSpaceDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4KL3DecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4DalitzDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4NeutronBetaDecayChannel*>(&channel) != nullptr or
           dynamic_cast<const G4PionRadiativeDecayChannel*>(&channel) != nullptr;
}

auto TargetStateNames() -> std::unordered_set<std::string> {
    std::unordered_set<std::string> result;
    const auto generatedStates{PDGHadronDecayData::StateTable()};
    for (auto&& state : std::as_const(generatedStates)) {
        result.emplace(std::string{state.parentName});
    }
    const auto fixedStates{FixedG4HadronDecayTableData::StateTable()};
    for (auto&& state : std::as_const(fixedStates)) {
        result.emplace(std::string{state.parentName});
    }
    return result;
}

auto FindMissingDaughterCandidate() -> std::optional<MissingDaughterCandidate> {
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
    collect(FixedG4HadronDecayTableData::StateTable(), FixedG4HadronDecayTableData::ChannelTable());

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
    return tryStates(FixedG4HadronDecayTableData::StateTable(), FixedG4HadronDecayTableData::ChannelTable());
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
            if (not CheckCondition(ChannelClassMatches(expected.channelClass, *channel),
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
    const auto expectedPrimary{generated ? 4829 : 184};
    const auto expectedFallback{generated ? 37 : 29};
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
            if (not KnownChannelClass(*channel)) {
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
    // Geant4 11.4's reference-counted handle does not tolerate copying a null
    // handle; real tracks always carry a touchable.
    const G4TouchableHandle touchable{new G4TouchableHistory};
    track.SetTouchableHandle(touchable);
    G4Step step{};
    step.SetStepLength(0.0);
    step.GetPreStepPoint()->SetGlobalTime(0.0);
    step.GetPostStepPoint()->SetGlobalTime(0.0);
    track.SetStep(&step);
    return process.PostStepDoIt(track, step);
}

auto CheckBreitWignerDistribution(std::string_view testName) -> bool {
    static_assert(Random::RandomNumberDistribution<Random::BreitWigner<>>);
    Random::BreitWigner<double> untruncated{0.0, 1.0};
    if (not CheckCondition(std::isinf(untruncated.Min()) and untruncated.Min() < 0 and
                               std::isinf(untruncated.Max()) and untruncated.Max() > 0,
                           "Default Breit-Wigner distribution is unexpectedly truncated")) {
        return false;
    }
    auto& rng{Env::RandomEngine()};
    int outsideUnitInterval{};
    std::vector<double> untruncatedSamples;
    untruncatedSamples.reserve(100'000);
    for (int i{}; i < 100'000; ++i) {
        const double sample{untruncated(rng)};
        if (not CheckCondition(std::isfinite(sample), "Untruncated Breit-Wigner produced a non-finite sample")) {
            return false;
        }
        untruncatedSamples.push_back(sample);
        if (std::abs(sample) > 1.0) {
            ++outsideUnitInterval;
        }
    }
    if (not CheckCondition(outsideUnitInterval > 0, "Untruncated Breit-Wigner produced no samples outside [-1, 1]")) {
        return false;
    }
    std::ranges::sort(untruncatedSamples);
    const auto median{untruncatedSamples[untruncatedSamples.size() / 2]};
    const auto lowerQuartile{untruncatedSamples[untruncatedSamples.size() / 4]};
    const auto upperQuartile{untruncatedSamples[untruncatedSamples.size() * 3 / 4]};
    if (not CheckCondition(std::abs(median) < 0.05 and std::abs((upperQuartile - lowerQuartile) - 2.0) < 0.1,
                           fmt::format("Untruncated Breit-Wigner shape is wrong: median={}, IQR={}",
                                       median, upperQuartile - lowerQuartile))) {
        return false;
    }
    Random::BreitWigner<double> truncated{0.0, 1.0, -1.0, 1.0};
    if (not CheckCondition(truncated.Min() == -1.0 and truncated.Max() == 1.0,
                           "Truncated Breit-Wigner bounds are wrong")) {
        return false;
    }
    double truncatedSum{};
    for (int i{}; i < 100'000; ++i) {
        const double sample{truncated(rng)};
        if (not CheckCondition(std::isfinite(sample) and sample >= -1.0 and sample <= 1.0,
                               "Truncated Breit-Wigner produced a sample outside its bounds")) {
            return false;
        }
        truncatedSum += sample;
    }
    const auto truncatedMean{truncatedSum / 100'000.0};
    if (not CheckCondition(std::abs(truncatedMean) < 0.03,
                           fmt::format("Truncated Breit-Wigner mean is wrong: {}", truncatedMean))) {
        return false;
    }
    const Random::BreitWignerParameter<double> customParameter{2.0, 0.5, -1.0, 4.0};
    for (int i{}; i < 10'000; ++i) {
        const double sample{untruncated(rng, customParameter)};
        if (not CheckCondition(std::isfinite(sample) and sample >= -1.0 and sample <= 4.0,
                               "Breit-Wigner parameter overload produced an out-of-range sample")) {
            return false;
        }
    }
    std::stringstream parameterStream;
    parameterStream << truncated.Parameter();
    Random::BreitWignerParameter<double> parsedParameter{};
    parameterStream >> parsedParameter;
    if (not CheckCondition(parameterStream and parsedParameter.Mu() == 0.0 and parsedParameter.Gamma() == 1.0 and
                               parsedParameter.Truncated() and parsedParameter.Infimum() == -1.0 and parsedParameter.Supremum() == 1.0,
                           "Truncated Breit-Wigner parameter stream roundtrip failed")) {
        return false;
    }
    std::stringstream untruncatedStream;
    untruncatedStream << untruncated.Parameter();
    Random::BreitWignerParameter<double> parsedUntruncated{};
    untruncatedStream >> parsedUntruncated;
    if (not CheckCondition(untruncatedStream and parsedUntruncated.Mu() == 0.0 and parsedUntruncated.Gamma() == 1.0 and
                               not parsedUntruncated.Truncated() and std::isinf(parsedUntruncated.Infimum()) and
                               parsedUntruncated.Infimum() < 0 and std::isinf(parsedUntruncated.Supremum()) and
                               parsedUntruncated.Supremum() > 0,
                           "Untruncated Breit-Wigner parameter stream roundtrip failed")) {
        return false;
    }
    Random::BreitWigner<double> adjustable{0.0, 1.0};
    adjustable.Truncation(-2.0, 2.0);
    if (not CheckCondition(adjustable.Min() == -2.0 and adjustable.Max() == 2.0, "Breit-Wigner Truncation did not set bounds")) {
        return false;
    }
    adjustable.RemoveTruncation();
    if (not CheckCondition(std::isinf(adjustable.Min()) and adjustable.Min() < 0 and std::isinf(adjustable.Max()) and
                               adjustable.Max() > 0 and not adjustable.Truncated(),
                           "Breit-Wigner RemoveTruncation did not restore unbounded support")) {
        return false;
    }
    std::stringstream invalidTruncationStream{"0 1 2"};
    Random::BreitWignerParameter<double> invalidTruncationParameter{};
    invalidTruncationStream >> invalidTruncationParameter;
    if (not CheckCondition(not invalidTruncationStream, "Breit-Wigner stream accepted an invalid truncation flag")) {
        return false;
    }
    std::stringstream missingBoundsStream{"0 1 1"};
    Random::BreitWignerParameter<double> missingBoundsParameter{};
    missingBoundsStream >> missingBoundsParameter;
    if (not CheckCondition(not missingBoundsStream, "Breit-Wigner stream accepted missing truncation bounds")) {
        return false;
    }
    // Invalid gamma values and reversed bounds are documented preconditions of
    // BreitWigner and are intentionally not checked at runtime.
    Mustard::MasterPrintLn("{}: BreitWigner default, truncation, shape, parameter overload and stream validation verified.", testName);
    return true;
}

auto CheckSyntheticPhaseSpaceDecays(std::string_view testName) -> bool {
    constexpr auto maxDaughters{PhaseSpaceDecayChannel::MaxDaughters()};
    if (not CheckCondition(maxDaughters == HadronDecayDataCommon::PhaseSpaceMaxDaughters() and maxDaughters == 12,
                           fmt::format("Unexpected phase-space maximum daughter count {}; generated header limit is {}",
                                       maxDaughters, HadronDecayDataCommon::PhaseSpaceMaxDaughters()))) {
        return false;
    }
    if (not CheckCondition(HadronDecayDataCommon::DynamicMassRelativeWidthThreshold() == 1.0e-3,
                           "Phase-space relative width threshold does not match the Geant4 1e-3 convention")) {
        return false;
    }
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    if (not CheckCondition(particleTable != nullptr, "Particle table is unavailable")) {
        return false;
    }
    const G4String parentName{"J/psi"};
    if (not CheckCondition(particleTable->FindParticle(parentName) != nullptr,
                           "J/psi is unavailable for synthetic phase-space checks")) {
        return false;
    }
    PhaseSpaceDecayChannel defaultRangeChannel{
        parentName, 1.0, {"pi0", "pi0"}
    };
    if (not CheckCondition(defaultRangeChannel.GetRangeMass() == HadronDecayDataCommon::DynamicMassFloorFactor(),
                           fmt::format("Phase-space default range mass {} differs from the generated header dynamic-mass floor factor {}",
                                       defaultRangeChannel.GetRangeMass(), HadronDecayDataCommon::DynamicMassFloorFactor()))) {
        return false;
    }
    const auto stateManager{G4StateManager::GetStateManager()};
    if (not CheckCondition(stateManager != nullptr, "Geant4 state manager is unavailable")) {
        return false;
    }
    const auto previousHandler{stateManager->GetExceptionHandler()};
    const auto handlerRestored{[&] {
        return CheckCondition(stateManager->GetExceptionHandler() == previousHandler,
                              "Geant4 exception handler was not restored after exception recording");
    }};
    constexpr muc::tolerance<double> endpointTolerance{};
    const auto checkDecay{[&](PhaseSpaceDecayChannel& channel, int expectedDaughters, double parentMass,
                              double* firstDaughterMass = nullptr) -> bool {
        std::unique_ptr<G4DecayProducts> products{channel.DecayIt(parentMass)};
        if (not CheckCondition(products != nullptr and products->entries() == expectedDaughters,
                               fmt::format("Phase-space channel for '{}' produced {} products, expected {}",
                                           parentName, products == nullptr ? -1 : products->entries(), expectedDaughters))) {
            return false;
        }
        G4LorentzVector sum{};
        for (int i{}; i < products->entries(); ++i) {
            const G4DynamicParticle* product{(*products)[i]};
            if (not CheckCondition(product != nullptr and product->GetDefinition() != nullptr and
                                       product->GetDefinition()->GetParticleName() == channel.GetDaughterName(i),
                                   fmt::format("Phase-space channel for '{}' produced a wrong daughter at index {}",
                                               parentName, i))) {
                return false;
            }
            const G4LorentzVector momentum{product->Get4Momentum()};
            if (not CheckCondition(std::isfinite(momentum.e()) and std::isfinite(momentum.x()) and
                                       std::isfinite(momentum.y()) and std::isfinite(momentum.z()),
                                   fmt::format("Phase-space channel for '{}' produced a non-finite momentum at index {}",
                                               parentName, i))) {
                return false;
            }
            sum += momentum;
        }
        if (firstDaughterMass != nullptr) {
            *firstDaughterMass = (*products)[0]->GetMass();
        }
        return CheckCondition(std::abs(sum.e() - parentMass) <= 1.0e-8 * parentMass and
                                  sum.vect().mag() <= 1.0e-8 * parentMass,
                              fmt::format("Phase-space channel for '{}' violates 4-momentum conservation: E={} |p|={} parent={}",
                                          parentName, sum.e(), sum.vect().mag(), parentMass));
    }};

    std::array<std::string_view, maxDaughters> names{};
    names.fill("pi0");
    // Cover every daughter-count branch of PhaseSpaceDecayChannel::DecayIt.
    for (int n{2}; n <= maxDaughters; ++n) {
        PhaseSpaceDecayChannel channel{parentName, 1.0, std::span<const std::string_view>{names}.first(n)};
        if (not checkDecay(channel, n, 4000.0)) {
            return false;
        }
    }
    Mustard::MasterPrintLn("{}: synthetic 2..12-body phase-space decays conserve 4-momentum.", testName);

    const std::array<std::string_view, 2> twoBodyNames{"delta+", "pi0"};
    PhaseSpaceDecayChannel twoBodyBroad{parentName, 1.0, std::span<const std::string_view>{twoBodyNames}};
    const std::array<std::string_view, 5> fiveBodyNames{"delta+", "pi0", "pi0", "pi0", "pi0"};
    PhaseSpaceDecayChannel fiveBodyBroad{parentName, 1.0, std::span<const std::string_view>{fiveBodyNames}};
    const auto checkDynamicMassSampling{[&](PhaseSpaceDecayChannel& channel, int expectedDaughters, double parentMass) -> bool {
        const auto firstDaughter{channel.GetDaughter(0)};
        if (not CheckCondition(firstDaughter != nullptr, "Dynamic-mass channel has no first daughter")) {
            return false;
        }
        const double nominalMass{firstDaughter->GetPDGMass()};
        bool varied{};
        for (int i{}; i < 50; ++i) {
            double sampledMass{};
            if (not checkDecay(channel, expectedDaughters, parentMass, &sampledMass)) {
                return false;
            }
            varied = varied or std::abs(sampledMass - nominalMass) > 1.0e-6;
        }
        return CheckCondition(varied, fmt::format("Dynamic daughter-mass sampling did not vary for a {}-body channel", expectedDaughters));
    }};
    if (not checkDynamicMassSampling(twoBodyBroad, 2, 1350.0) or
        not checkDynamicMassSampling(fiveBodyBroad, 5, 1750.0)) {
        return false;
    }
    Mustard::MasterPrintLn("{}: dynamic daughter-mass sampling verified for 2- and 5-body channels.", testName);

    const std::array<std::string_view, maxDaughters + 1> badNames{[] {
        std::array<std::string_view, maxDaughters + 1> result{};
        result.fill("pi0");
        return result;
    }()};
    // This test installs a non-aborting G4 exception handler to verify the
    // FatalException notification for invalid arguments.  It intentionally does
    // not test the default fatal termination path.
    const auto rejects{[&](int numberOfDaughters) -> bool {
        ScopedExceptionRecorder recorder{};
        [[maybe_unused]] PhaseSpaceDecayChannel bad{parentName, 1.0,
                                                    std::span<const std::string_view>{badNames}.first(numberOfDaughters)};
        return recorder.Entries().size() == 1 and recorder.Entries().front().severity == FatalException and
               recorder.Entries().front().description.find("Expected between 2 and 12 daughters") != std::string::npos;
    }};
    if (not CheckCondition(rejects(1) and rejects(13),
                           "Phase-space daughter-count validation did not raise fatal Geant4 exceptions for 1 and 13 daughters") or
        not handlerRestored()) {
        return false;
    }
    // Nested recording must restore the outer recorder; an exception thrown by
    // the recorded action must restore the previous handler before propagating.
    int nestedInnerEntries{};
    bool nestedOuterRestored{};
    const auto nestedOuterEntries{RecordExceptions([&] {
        const auto outerHandler{stateManager->GetExceptionHandler()};
        const auto innerEntries{RecordExceptions([&] {
            [[maybe_unused]] PhaseSpaceDecayChannel bad{parentName, 1.0, {"pi0"}};
        })};
        nestedInnerEntries = static_cast<int>(innerEntries.size());
        nestedOuterRestored = stateManager->GetExceptionHandler() == outerHandler;
    })};
    bool thrownActionCaught{};
    try {
        [[maybe_unused]] const auto entries{RecordExceptions([] {
            Throw<std::runtime_error>("Expected exception from a recorded action.");
        })};
    } catch (const std::runtime_error&) {
        thrownActionCaught = true;
    }
    if (not CheckCondition(nestedOuterEntries.empty() and nestedInnerEntries == 1 and nestedOuterRestored,
                           "Nested exception recording did not restore the outer handler") or
        not CheckCondition(thrownActionCaught, "RecordExceptions did not propagate an exception from the recorded action") or
        not handlerRestored()) {
        return false;
    }
    Mustard::MasterPrintLn("{}: G4 exception handler restoration verified for nested and throwing recordings.", testName);

    PhaseSpaceDecayChannel gammaGamma{
        parentName, 1.0, {"gamma", "gamma"}
    };
    if (not CheckCondition(gammaGamma.GetParent() != nullptr and gammaGamma.IsOKWithParentMass(0.0) and
                               gammaGamma.IsOKWithParentMass(-1.0),
                           "Massless gamma-gamma channel is not open at literal zero and negative parent mass")) {
        return false;
    }
    std::unique_ptr<G4DecayProducts> gammaProducts{gammaGamma.DecayIt(0.0)};
    if (not CheckCondition(gammaProducts != nullptr and gammaProducts->entries() == 2,
                           "Massless gamma-gamma decay at parent mass zero did not return two products")) {
        return false;
    }
    G4LorentzVector gammaSum{};
    for (int i{}; i < gammaProducts->entries(); ++i) {
        gammaSum += (*gammaProducts)[i]->Get4Momentum();
    }
    if (not CheckCondition(gammaSum.e() == 0.0 and gammaSum.vect().mag() == 0.0,
                           fmt::format("Massless gamma-gamma decay at parent mass zero is not at rest: E={} |p|={}",
                                       gammaSum.e(), gammaSum.vect().mag()))) {
        return false;
    }
    Mustard::MasterPrintLn("{}: massless equality threshold returns zero-momentum products.", testName);

    PhaseSpaceDecayChannel twoPion{
        parentName, 1.0, {"pi0", "pi0"}
    };
    const double twoPionSumMass{2 * twoPion.GetDaughter(0)->GetPDGMass()};
    if (not CheckCondition(twoPion.IsOKWithParentMass(twoPionSumMass) and
                               not twoPion.IsOKWithParentMass(twoPionSumMass - 1.0),
                           "Two-body open predicate does not respect the exact nominal threshold")) {
        return false;
    }
    std::unique_ptr<G4DecayProducts> thresholdProducts{twoPion.DecayIt(twoPionSumMass)};
    if (not CheckCondition(thresholdProducts != nullptr and thresholdProducts->entries() == 2,
                           "Two-body exact-threshold decay did not return two products")) {
        return false;
    }
    G4LorentzVector thresholdSum{};
    for (int i{}; i < thresholdProducts->entries(); ++i) {
        thresholdSum += (*thresholdProducts)[i]->Get4Momentum();
    }
    if (not CheckCondition(std::abs(thresholdSum.e() - twoPionSumMass) <= 1.0e-9 and
                               thresholdSum.vect().mag() <= 1.0e-9,
                           fmt::format("Two-body exact-threshold decay does not conserve 4-momentum: E={} |p|={} expected={}",
                                       thresholdSum.e(), thresholdSum.vect().mag(), twoPionSumMass))) {
        return false;
    }
    Mustard::MasterPrintLn("{}: exact positive-mass threshold returns zero-momentum products.", testName);

    if (not CheckCondition(twoBodyBroad.IsOKWithParentMass(1350.0) and
                               not twoBodyBroad.IsOKWithParentMass(1000.0) and
                               fiveBodyBroad.IsOKWithParentMass(1750.0) and
                               not fiveBodyBroad.IsOKWithParentMass(1400.0),
                           "Custom dynamic-mass open predicate disagrees with the sampler window")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: custom dynamic-mass open predicate matches the sampler window.", testName);

    std::unique_ptr<G4DecayProducts> negativeMassProducts{gammaGamma.DecayIt(-1.0)};
    G4LorentzVector negativeMassSum{};
    if (negativeMassProducts != nullptr) {
        for (int i{}; i < negativeMassProducts->entries(); ++i) {
            negativeMassSum += (*negativeMassProducts)[i]->Get4Momentum();
        }
    }
    if (not CheckCondition(negativeMassProducts != nullptr and negativeMassProducts->entries() == 2 and
                               std::abs(negativeMassSum.e() - gammaGamma.GetParentMass()) <= 1.0e-8 * gammaGamma.GetParentMass() and
                               negativeMassSum.vect().mag() <= 1.0e-8 * gammaGamma.GetParentMass(),
                           "Negative parent mass did not select the nominal parent mass in DecayIt")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: negative parent mass selects nominal mass in DecayIt.", testName);

    std::unique_ptr<G4DecayProducts> closedProducts{};
    const auto closedEntries{RecordExceptions([&] {
        closedProducts.reset(twoPion.DecayIt(twoPionSumMass - 1.0));
    })};
    if (not CheckCondition(closedProducts != nullptr and closedProducts->entries() == 0 and
                               closedEntries.size() == 1 and closedEntries.front().severity == JustWarning and
                               closedEntries.front().description.find("Cannot generate") != std::string::npos,
                           "Closed channel did not emit a warning and return empty products")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: closed channel warns and returns empty products.", testName);

    const auto emptyParentEntries{RecordExceptions([&] {
        [[maybe_unused]] PhaseSpaceDecayChannel bad{
            "", 1.0, {"pi0", "pi0"}
        };
    })};
    if (not CheckCondition(emptyParentEntries.size() == 1 and emptyParentEntries.front().severity == FatalException and
                               emptyParentEntries.front().description.find("Parent name must not be empty") != std::string::npos,
                           "Empty parent name did not raise the expected fatal exception")) {
        return false;
    }
    const auto emptyDaughterEntries{RecordExceptions([&] {
        [[maybe_unused]] PhaseSpaceDecayChannel bad{
            parentName, 1.0, {"pi0", ""}
        };
    })};
    if (not CheckCondition(emptyDaughterEntries.size() == 1 and emptyDaughterEntries.front().severity == FatalException and
                               emptyDaughterEntries.front().description.find("empty daughter name at index 1") != std::string::npos,
                           "Empty daughter name did not raise the expected fatal exception")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: empty parent and daughter names raise fatal exceptions.", testName);

    PhaseSpaceDecayChannel zeroRange{
        parentName, 1.0, {"delta+", "pi0"}
    };
    zeroRange.SetRangeMass(0.0);
    const double zeroRangeSumMass{zeroRange.GetDaughter(0)->GetPDGMass() + zeroRange.GetDaughter(1)->GetPDGMass()};
    if (not CheckCondition(zeroRange.IsOKWithParentMass(zeroRangeSumMass) and
                               not zeroRange.IsOKWithParentMass(zeroRangeSumMass - 1.0),
                           "Zero range mass did not reduce the channel to the nominal-mass threshold")) {
        return false;
    }
    std::unique_ptr<G4DecayProducts> zeroRangeProducts{zeroRange.DecayIt(zeroRangeSumMass)};
    G4LorentzVector zeroRangeSum{};
    if (zeroRangeProducts != nullptr) {
        for (int i{}; i < zeroRangeProducts->entries(); ++i) {
            zeroRangeSum += (*zeroRangeProducts)[i]->Get4Momentum();
        }
    }
    if (not CheckCondition(zeroRangeProducts != nullptr and zeroRangeProducts->entries() == 2 and
                               std::abs(zeroRangeSum.e() - zeroRangeSumMass) <= 1.0e-8 * zeroRangeSumMass and
                               zeroRangeSum.vect().mag() <= 1.0e-8 * zeroRangeSumMass,
                           "Zero range mass did not produce zero-momentum products at the nominal threshold")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: zero range mass behaves as the Geant4 zero-width limit.", testName);

    PhaseSpaceDecayChannel invalidRange{
        parentName, 1.0, {"delta+", "pi0"}
    };
    invalidRange.SetRangeMass(std::numeric_limits<double>::infinity());
    const auto invalidRangeEntries{RecordExceptions([&] {
        [[maybe_unused]] const bool open{invalidRange.IsOKWithParentMass(1350.0)};
    })};
    if (not CheckCondition(invalidRangeEntries.size() == 1 and invalidRangeEntries.front().severity == FatalException and
                               invalidRangeEntries.front().description.find("Invalid decay range mass") != std::string::npos,
                           "Invalid decay range mass did not raise the expected fatal exception")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: invalid decay range mass raises a fatal exception.", testName);

    const auto checkBroadThresholdBoundary{[&](PhaseSpaceDecayChannel& channel, int expectedDaughters) -> bool {
        double sumMass{};
        for (int i{}; i < expectedDaughters; ++i) {
            const auto daughter{channel.GetDaughter(i)};
            if (not CheckCondition(daughter != nullptr, "Broad-threshold channel has a null daughter")) {
                return false;
            }
            sumMass += daughter->GetPDGMass();
        }
        const auto toleranceAtSum{endpointTolerance.at(sumMass, sumMass)};
        const std::array<double, 3> parentMasses{sumMass - 0.5 * toleranceAtSum, sumMass, sumMass + 0.5 * toleranceAtSum};
        for (auto&& parentMass : std::as_const(parentMasses)) {
            if (not CheckCondition(channel.IsOKWithParentMass(parentMass),
                                   fmt::format("Broad {}-body channel is not open at mass {:.17g} near nominal threshold {:.17g}",
                                               expectedDaughters, parentMass, sumMass))) {
                return false;
            }
            std::unique_ptr<G4DecayProducts> products{};
            const auto entries{RecordExceptions([&] {
                products.reset(channel.DecayIt(parentMass));
            })};
            if (not CheckCondition(entries.empty() and products != nullptr and products->entries() == expectedDaughters,
                                   fmt::format("Broad {}-body channel failed at mass {:.17g} near nominal threshold {:.17g}",
                                               expectedDaughters, parentMass, sumMass))) {
                return false;
            }
            G4LorentzVector sum{};
            for (int i{}; i < products->entries(); ++i) {
                sum += (*products)[i]->Get4Momentum();
            }
            const auto tolerance{1.0e-7 * std::max(1.0, parentMass)};
            if (not CheckCondition(std::abs(sum.e() - parentMass) <= tolerance and sum.vect().mag() <= tolerance,
                                   fmt::format("Broad {}-body channel violates 4-momentum conservation at mass {:.17g}: E={} |p|={}",
                                               expectedDaughters, parentMass, sum.e(), sum.vect().mag()))) {
                return false;
            }
        }
        return true;
    }};
    if (not checkBroadThresholdBoundary(twoBodyBroad, 2) or
        not checkBroadThresholdBoundary(fiveBodyBroad, 5)) {
        return false;
    }
    Mustard::MasterPrintLn("{}: broad 2- and 5-body channels remain open and conserve 4-momentum at the nominal threshold.", testName);

    const auto checkEndpointWindow{[&](PhaseSpaceDecayChannel& channel, int expectedDaughters, std::string_view label) -> bool {
        double sumMass{};
        for (int i{}; i < expectedDaughters; ++i) {
            const auto daughter{channel.GetDaughter(i)};
            if (not CheckCondition(daughter != nullptr, "Endpoint-window channel has a null daughter")) {
                return false;
            }
            sumMass += daughter->GetPDGMass();
        }
        const auto toleranceAtSum{endpointTolerance.at(sumMass, sumMass)};
        const auto exactMass{sumMass};
        const auto insideMass{sumMass + 0.5 * toleranceAtSum};
        const auto wideInsideMass{sumMass + 1.0e-12 * std::max(1.0, sumMass)};
        const auto outsideMass{sumMass + 2.0 * toleranceAtSum};
        const auto belowMass{sumMass - 0.5 * toleranceAtSum};
        const auto checkEndpoint{[&](double parentMass) -> bool {
            std::unique_ptr<G4DecayProducts> products{};
            const auto entries{RecordExceptions([&] {
                products.reset(channel.DecayIt(parentMass));
            })};
            if (not CheckCondition(entries.empty(),
                                   fmt::format("{} endpoint DecayIt at mass {:.17g} emitted an unexpected warning or exception",
                                               label, parentMass))) {
                return false;
            }
            if (not CheckCondition(products != nullptr and products->entries() == expectedDaughters,
                                   fmt::format("{} endpoint DecayIt at mass {:.17g} returned {} products, expected {}",
                                               label, parentMass, products == nullptr ? -1 : products->entries(), expectedDaughters))) {
                return false;
            }
            G4LorentzVector sum{};
            double maxMomentum{};
            for (int i{}; i < products->entries(); ++i) {
                sum += (*products)[i]->Get4Momentum();
                maxMomentum = std::max(maxMomentum, (*products)[i]->GetMomentum().mag());
            }
            const auto tolerance{endpointTolerance.at(parentMass, sumMass)};
            const auto residual{parentMass - sum.e()};
            return CheckCondition(maxMomentum == 0.0 and sum.vect().mag() == 0.0 and
                                      std::abs(sum.e() - sumMass) <= 1.0e-12 * std::max(1.0, sumMass) and
                                      residual >= 0.0 and residual <= tolerance and
                                      std::abs(residual - (parentMass - sumMass)) <= 1.0e-12 * std::max(1.0, parentMass),
                                  fmt::format("{} endpoint DecayIt at mass {:.17g} is inconsistent: E={} |p|={} maxP={} residual={} tolerance={} sum={}",
                                              label, parentMass, sum.e(), sum.vect().mag(), maxMomentum, residual, tolerance, sumMass));
        }};
        const auto checkGenerated{[&](double parentMass) -> bool {
            std::unique_ptr<G4DecayProducts> products{};
            const auto entries{RecordExceptions([&] {
                products.reset(channel.DecayIt(parentMass));
            })};
            if (not CheckCondition(entries.empty(),
                                   fmt::format("{} generated DecayIt at mass {:.17g} emitted an unexpected warning or exception",
                                               label, parentMass))) {
                return false;
            }
            if (not CheckCondition(products != nullptr and products->entries() == expectedDaughters,
                                   fmt::format("{} generated DecayIt at mass {:.17g} returned {} products, expected {}",
                                               label, parentMass, products == nullptr ? -1 : products->entries(), expectedDaughters))) {
                return false;
            }
            G4LorentzVector sum{};
            double maxMomentum{};
            for (int i{}; i < products->entries(); ++i) {
                sum += (*products)[i]->Get4Momentum();
                maxMomentum = std::max(maxMomentum, (*products)[i]->GetMomentum().mag());
            }
            const auto tolerance{1.0e-9 * std::max(1.0, parentMass)};
            return CheckCondition(maxMomentum > 0.0,
                                  fmt::format("{} outside-window DecayIt at mass {:.17g} returned zero-momentum endpoint products",
                                              label, parentMass)) and
                   CheckCondition(std::abs(sum.e() - parentMass) <= tolerance and sum.vect().mag() <= tolerance,
                                  fmt::format("{} outside-window DecayIt at mass {:.17g} violates 4-momentum conservation: E={} |p|={}",
                                              label, parentMass, sum.e(), sum.vect().mag()));
        }};
        if (not CheckCondition(not channel.IsOKWithParentMass(belowMass) and channel.IsOKWithParentMass(exactMass) and
                                   channel.IsOKWithParentMass(insideMass) and channel.IsOKWithParentMass(wideInsideMass) and
                                   channel.IsOKWithParentMass(outsideMass),
                               fmt::format("{} endpoint open predicate is wrong at the threshold boundaries", label))) {
            return false;
        }
        std::unique_ptr<G4DecayProducts> belowProducts{};
        const auto belowEntries{RecordExceptions([&] {
            belowProducts.reset(channel.DecayIt(belowMass));
        })};
        if (not CheckCondition(belowProducts != nullptr and belowProducts->entries() == 0 and
                                   belowEntries.size() == 1 and belowEntries.front().severity == JustWarning and
                                   belowEntries.front().description.find("Cannot generate") != std::string::npos,
                               fmt::format("{} below-threshold DecayIt did not warn and return empty products", label))) {
            return false;
        }
        // The tiny offset above sum is much larger than the absolute epsilon yet
        // still inside the sqrt-epsilon endpoint window; the below-sum case is closed.
        return checkEndpoint(exactMass) and
               checkEndpoint(insideMass) and
               checkEndpoint(wideInsideMass) and
               checkGenerated(outsideMass);
    }};
    PhaseSpaceDecayChannel endpointTwoBody{
        parentName, 1.0, {"pi0", "pi0"}
    };
    PhaseSpaceDecayChannel endpointThreeBody{
        parentName, 1.0, {"pi0", "pi0", "pi0"}
    };
    PhaseSpaceDecayChannel endpointFourBody{
        parentName, 1.0, {"pi+", "pi0", "pi0", "pi0"}
    };
    PhaseSpaceDecayChannel endpointFiveBody{
        parentName, 1.0, {"pi0", "pi0", "pi0", "pi0", "pi0"}
    };
    if (not checkEndpointWindow(endpointTwoBody, 2, "2-body") or
        not checkEndpointWindow(endpointThreeBody, 3, "3-body") or
        not checkEndpointWindow(endpointFourBody, 4, "4-body") or
        not checkEndpointWindow(endpointFiveBody, 5, "5-body")) {
        return false;
    }
    Mustard::MasterPrintLn("{}: no-width endpoint window is one-sided and sqrt-epsilon wide for 2..5-body channels.", testName);
    return handlerRestored();
}

auto CheckInstalledPhaseSpaceDecays(std::string_view testName) -> bool {
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    if (not CheckCondition(particleTable != nullptr, "Particle table is unavailable")) {
        return false;
    }
    const auto iterator{particleTable->GetIterator()};
    if (not CheckCondition(iterator != nullptr, "Particle iterator is unavailable")) {
        return false;
    }
    const auto stateManager{G4StateManager::GetStateManager()};
    if (not CheckCondition(stateManager != nullptr, "Geant4 state manager is unavailable")) {
        return false;
    }
    const auto previousHandler{stateManager->GetExceptionHandler()};
    constexpr int expectedPhaseSpaceChannels{5060}; // 4847 generated + 213 fixed.
    constexpr int expectedThresholdChannels{3071};
    constexpr int expectedThresholdDecays{2 * expectedThresholdChannels};
    constexpr std::array<int, PhaseSpaceDecayChannel::MaxDaughters() + 1> expectedThresholdChannelsByDaughterCount{
        0, 0, 1511, 846, 483, 197, 26, 7, 0, 1, 0, 0, 0};
    const auto dynamicMassFloorFactor{HadronDecayDataCommon::DynamicMassFloorFactor()};
    const auto dynamicMassRelativeWidthThreshold{HadronDecayDataCommon::DynamicMassRelativeWidthThreshold()};
    constexpr muc::tolerance<double> endpointTolerance{};
    int checked{};
    int failures{};
    int nominalWarningChannels{};
    int floorChecked{};
    int floorMultiBodyChecked{};
    int floorFailures{};
    int floorWarningChannels{};
    int thresholdChannels{};
    int thresholdDecays{};
    int thresholdFailures{};
    int unresolvedDaughters{};
    int rangeMassMismatches{};
    std::array<int, PhaseSpaceDecayChannel::MaxDaughters() + 1> thresholdChannelsByDaughterCount{};
    {
        ScopedExceptionRecorder recorder{};
        iterator->reset();
        while ((*iterator)()) {
            const G4ParticleDefinition* particle{iterator->value()};
            if (particle == nullptr or particle->GetDecayTable() == nullptr) {
                continue;
            }
            const auto table{particle->GetDecayTable()};
            const double nominalMass{particle->GetPDGMass()};
            const double floor{std::max(0.0, nominalMass - dynamicMassFloorFactor * particle->GetPDGWidth())};
            for (int i{}; i < table->entries(); ++i) {
                const auto channel{table->GetDecayChannel(i)};
                if (dynamic_cast<const PhaseSpaceDecayChannel*>(channel) == nullptr) {
                    continue;
                }
                const auto daughterCount{channel->GetNumberOfDaughters()};
                ++checked;
                if (channel->GetRangeMass() != dynamicMassFloorFactor) {
                    ++rangeMassMismatches;
                }
                recorder.Clear();
                std::unique_ptr<G4DecayProducts> products{channel->DecayIt(nominalMass)};
                const auto& nominalEntries{recorder.Entries()};
                if (not nominalEntries.empty()) {
                    ++nominalWarningChannels;
                }
                bool ok{nominalEntries.empty() and products != nullptr and products->entries() == daughterCount};
                if (ok) {
                    G4LorentzVector sum{};
                    for (int j{}; j < products->entries(); ++j) {
                        sum += (*products)[j]->Get4Momentum();
                    }
                    if (std::abs(sum.e() - nominalMass) > 1.0e-7 * nominalMass or
                        sum.vect().mag() > 1.0e-7 * nominalMass) {
                        if (failures < 5) {
                            Mustard::MasterPrintLn("{}: 4-momentum conservation failed for '{}' channel {}.",
                                                   testName, particle->GetParticleName(), i);
                        }
                        ok = false;
                    }
                } else if (failures < 5) {
                    if (not nominalEntries.empty()) {
                        Mustard::MasterPrintLn("{}: channel {} of '{}' emitted a warning at nominal mass: {}.",
                                               testName, i, particle->GetParticleName(), nominalEntries.front().description);
                    } else {
                        Mustard::MasterPrintLn("{}: channel {} of '{}' produced {} products at nominal mass, expected {}.",
                                               testName, i, particle->GetParticleName(),
                                               products == nullptr ? -1 : products->entries(), daughterCount);
                    }
                }
                if (not ok) {
                    ++failures;
                }
                if (channel->IsOKWithParentMass(floor)) {
                    ++floorChecked;
                    if (daughterCount >= 3) {
                        ++floorMultiBodyChecked;
                    }
                    recorder.Clear();
                    std::unique_ptr<G4DecayProducts> floorProducts{channel->DecayIt(floor)};
                    const auto& floorEntries{recorder.Entries()};
                    if (not floorEntries.empty()) {
                        ++floorWarningChannels;
                    }
                    bool floorOk{floorEntries.empty() and floorProducts != nullptr and floorProducts->entries() == daughterCount};
                    if (floorOk) {
                        G4LorentzVector sum{};
                        for (int j{}; j < floorProducts->entries(); ++j) {
                            sum += (*floorProducts)[j]->Get4Momentum();
                        }
                        const auto tolerance{1.0e-7 * std::max(1.0, floor)};
                        if (std::abs(sum.e() - floor) > tolerance or sum.vect().mag() > tolerance) {
                            if (floorFailures < 5) {
                                Mustard::MasterPrintLn("{}: 4-momentum conservation failed for '{}' channel {} at the dynamic floor.",
                                                       testName, particle->GetParticleName(), i);
                            }
                            floorOk = false;
                        }
                    } else if (floorFailures < 5) {
                        if (not floorEntries.empty()) {
                            Mustard::MasterPrintLn("{}: channel {} of '{}' emitted a warning at the dynamic floor: {}.",
                                                   testName, i, particle->GetParticleName(), floorEntries.front().description);
                        } else {
                            Mustard::MasterPrintLn("{}: channel {} of '{}' produced {} products at the dynamic floor, expected {}.",
                                                   testName, i, particle->GetParticleName(),
                                                   floorProducts == nullptr ? -1 : floorProducts->entries(), daughterCount);
                        }
                    }
                    if (not floorOk) {
                        ++floorFailures;
                    }
                }
                double sumNominal{};
                bool withWidth{};
                bool daughtersResolved{true};
                for (int j{}; j < daughterCount; ++j) {
                    const auto daughter{channel->GetDaughter(j)};
                    if (daughter == nullptr) {
                        daughtersResolved = false;
                        break;
                    }
                    sumNominal += daughter->GetPDGMass();
                    withWidth = withWidth or daughter->GetPDGWidth() > dynamicMassRelativeWidthThreshold * daughter->GetPDGMass();
                }
                if (not daughtersResolved) {
                    ++unresolvedDaughters;
                    continue;
                }
                if (withWidth or not channel->IsOKWithParentMass(sumNominal)) {
                    continue;
                }
                ++thresholdChannels;
                ++thresholdChannelsByDaughterCount[daughterCount];
                const auto toleranceAtSum{endpointTolerance.at(sumNominal, sumNominal)};
                const std::array<double, 2> parentMasses{sumNominal, sumNominal + 0.5 * toleranceAtSum};
                for (int pass{}; pass < ssize(parentMasses); ++pass) {
                    const auto parentMass{parentMasses[pass]};
                    recorder.Clear();
                    std::unique_ptr<G4DecayProducts> thresholdProducts{channel->DecayIt(parentMass)};
                    const auto& entries{recorder.Entries()};
                    ++thresholdDecays;
                    bool thresholdOk{entries.empty() and thresholdProducts != nullptr and
                                     thresholdProducts->entries() == daughterCount};
                    if (thresholdOk) {
                        G4LorentzVector sum{};
                        double maxMomentum{};
                        for (int j{}; j < thresholdProducts->entries(); ++j) {
                            sum += (*thresholdProducts)[j]->Get4Momentum();
                            maxMomentum = std::max(maxMomentum, (*thresholdProducts)[j]->GetMomentum().mag());
                        }
                        const auto tolerance{endpointTolerance.at(parentMass, sumNominal)};
                        const auto residual{parentMass - sum.e()};
                        thresholdOk = maxMomentum == 0.0 and sum.vect().mag() == 0.0 and
                                      std::abs(sum.e() - sumNominal) <= 1.0e-12 * std::max(1.0, sumNominal) and
                                      residual >= 0.0 and residual <= tolerance;
                    }
                    if (not thresholdOk) {
                        if (thresholdFailures < 5) {
                            Mustard::MasterPrintLn("{}: channel {} of '{}' ({} daughters) failed at the {} threshold mass {:.17g}.",
                                                   testName, i, particle->GetParticleName(), daughterCount,
                                                   pass == 0 ? "exact" : "near", parentMass);
                        }
                        ++thresholdFailures;
                    }
                }
            }
        }
    }
    if (not CheckCondition(stateManager->GetExceptionHandler() == previousHandler,
                           "Geant4 exception handler was not restored after the installed phase-space scan")) {
        return false;
    }
    if (not CheckCondition(checked == expectedPhaseSpaceChannels and failures == 0 and nominalWarningChannels == 0,
                           fmt::format("expected {} installed phase-space channels with no warnings, checked {} with {} failures and {} warning channels",
                                       expectedPhaseSpaceChannels, checked, failures, nominalWarningChannels))) {
        return false;
    }
    if (not CheckCondition(floorChecked > 0 and floorMultiBodyChecked > 0 and floorFailures == 0 and floorWarningChannels == 0,
                           fmt::format("dynamic-floor check: {} open channels ({} multi-body), {} failed, {} warning channels",
                                       floorChecked, floorMultiBodyChecked, floorFailures, floorWarningChannels))) {
        return false;
    }
    if (not CheckCondition(unresolvedDaughters == 0,
                           fmt::format("{} installed phase-space channels have an unresolved daughter", unresolvedDaughters))) {
        return false;
    }
    if (not CheckCondition(rangeMassMismatches == 0,
                           fmt::format("{} installed phase-space channels have a decay range mass different from the dynamic-mass floor factor {}",
                                       rangeMassMismatches, dynamicMassFloorFactor))) {
        return false;
    }
    if (not CheckCondition(thresholdChannels == expectedThresholdChannels and
                               thresholdDecays == expectedThresholdDecays and
                               thresholdFailures == 0,
                           fmt::format("threshold endpoint check: {} no-width channels / {} decays, expected {} channels / {} decays; {} failed",
                                       thresholdChannels, thresholdDecays, expectedThresholdChannels, expectedThresholdDecays, thresholdFailures))) {
        return false;
    }
    for (int n{2}; n <= PhaseSpaceDecayChannel::MaxDaughters(); ++n) {
        if (not CheckCondition(thresholdChannelsByDaughterCount[n] == expectedThresholdChannelsByDaughterCount[n],
                               fmt::format("threshold endpoint {}-daughter channel count is {}, expected {}",
                                           n, thresholdChannelsByDaughterCount[n], expectedThresholdChannelsByDaughterCount[n]))) {
            return false;
        }
    }
    std::string thresholdChannelSummary;
    for (int n{2}; n <= PhaseSpaceDecayChannel::MaxDaughters(); ++n) {
        if (thresholdChannelsByDaughterCount[n] > 0) {
            if (not thresholdChannelSummary.empty()) {
                thresholdChannelSummary += ", ";
            }
            thresholdChannelSummary += fmt::format("N={}: {}", n, thresholdChannelsByDaughterCount[n]);
        }
    }
    Mustard::MasterPrintLn("{}: {} installed phase-space channels decayed at nominal mass with 4-momentum conservation and no warnings.",
                           testName, checked);
    Mustard::MasterPrintLn("{}: {} installed phase-space channels ({} multi-body) decayed at the dynamic floor with 4-momentum conservation and no warnings.",
                           testName, floorChecked, floorMultiBodyChecked);
    Mustard::MasterPrintLn("{}: {} no-width installed channels / {} endpoint decays checked without warnings ({}).",
                           testName, thresholdChannels, thresholdDecays, thresholdChannelSummary);
    return true;
}

auto CheckFallbackSelection(std::string_view testName) -> bool {
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    if (not CheckCondition(particleTable != nullptr, "Particle table is unavailable")) {
        return false;
    }

    struct FallbackState {
        std::string name;
        G4ParticleDefinition* particle;
        G4DecayTable* table;
        std::vector<int> fallbackIndices;
        std::vector<int> nonFallbackIndices;
    };
    std::vector<FallbackState> fallbackStates{};
    const auto collectFallbackStates{[&](const auto& states, const auto& channels) -> bool {
        const std::span<const ChannelData> channelSpan{channels};
        for (auto&& state : std::as_const(states)) {
            const auto particle{FindDecayParticle(state.parentName)};
            if (not CheckCondition(particle != nullptr,
                                   fmt::format("Fallback state '{}' is not defined in the particle table", state.parentName))) {
                return false;
            }
            const auto table{particle->GetDecayTable()};
            if (not CheckCondition(table != nullptr and table->entries() == state.channelCount,
                                   fmt::format("Fallback state '{}' has no installed table with {} channels", state.parentName, state.channelCount)) or
                not CheckCondition(state.firstChannel >= 0 and state.firstChannel + state.channelCount <= ssize(channelSpan),
                                   fmt::format("Fallback state '{}' has a channel range outside the header table", state.parentName))) {
                return false;
            }
            FallbackState info{std::string{state.parentName}, particle, table, {}, {}};
            for (int i{}; i < state.channelCount; ++i) {
                const auto& channel{channelSpan[state.firstChannel + i]};
                if (channel.channelType == ChannelType::TechnicalFallback) {
                    info.fallbackIndices.push_back(i);
                } else {
                    info.nonFallbackIndices.push_back(i);
                }
            }
            if (not info.fallbackIndices.empty()) {
                fallbackStates.push_back(std::move(info));
            }
        }
        return true;
    }};
    if (not collectFallbackStates(PDGHadronDecayData::StateTable(), PDGHadronDecayData::ChannelTable()) or
        not collectFallbackStates(FixedG4HadronDecayTableData::StateTable(), FixedG4HadronDecayTableData::ChannelTable())) {
        return false;
    }
    if (not CheckCondition(not fallbackStates.empty(), "No installed state has a technical fallback channel")) {
        return false;
    }

    const auto isFallbackChannel{[&](const FallbackState& state, const G4VDecayChannel* channel) {
        return std::ranges::any_of(state.fallbackIndices, [&](int i) {
            return channel == state.table->GetDecayChannel(i);
        });
    }};
    const auto isNonFallbackChannel{[&](const FallbackState& state, const G4VDecayChannel* channel) {
        return std::ranges::any_of(state.nonFallbackIndices, [&](int i) {
            return channel == state.table->GetDecayChannel(i);
        });
    }};
    const auto anyFallbackOpen{[&](const FallbackState& state, double parentMass) {
        return std::ranges::any_of(state.fallbackIndices, [&](int i) {
            return state.table->GetDecayChannel(i)->IsOKWithParentMass(parentMass);
        });
    }};
    const auto anyNonFallbackOpen{[&](const FallbackState& state, double parentMass) {
        return std::ranges::any_of(state.nonFallbackIndices, [&](int i) {
            return state.table->GetDecayChannel(i)->IsOKWithParentMass(parentMass);
        });
    }};
    const auto describeChannel{[](const G4VDecayChannel* channel) {
        return channel == nullptr ? std::string{"null"} : fmt::format("'{}' (BR {:.17g})", channel->GetDaughterName(0), channel->GetBR());
    }};
    const auto fallbackOnlyOpenCandidateMasses{[&](const FallbackState& state) {
        // Candidate masses are the fallback daughter mass sums (plus a small
        // offset for broad daughters) and zero for massless gamma-gamma fallbacks.
        std::vector<double> masses{0.0};
        for (auto&& i : std::as_const(state.fallbackIndices)) {
            const auto channel{state.table->GetDecayChannel(i)};
            double sumMass{};
            bool resolved{true};
            for (int j{}; j < channel->GetNumberOfDaughters(); ++j) {
                const auto daughter{channel->GetDaughter(j)};
                if (daughter == nullptr) {
                    resolved = false;
                    break;
                }
                sumMass += daughter->GetPDGMass();
            }
            if (resolved) {
                masses.push_back(sumMass);
                masses.push_back(sumMass + 1.0);
            }
        }
        return masses;
    }};

    // Under the eps/4 target fallback weight, the expected number of fallback
    // hits in the base-open draws below is O(1e-11); a transient 1e-9 header
    // weight raises it to O(1e-4).
    constexpr int fallbackOnlyMassSamples{1000};
    constexpr int nominalBaseSamples{1000};
    constexpr int fallbackOnlyStateSamples{100};
    int fallbackOnlyMassStates{};
    int fallbackOnlyMassSelections{};
    int fallbackOnlyMassFailures{};
    int nominalBaseStates{};
    int nominalFallbackOpenStates{};
    int nominalBaseSelections{};
    int nominalBaseFailures{};
    int fallbackOnlyStates{};
    int fallbackOnlyStateSelections{};
    int fallbackOnlyStateFailures{};
    for (auto&& state : std::as_const(fallbackStates)) {
        if (state.nonFallbackIndices.empty()) {
            const auto nominalMass{state.particle->GetPDGMass()};
            ++fallbackOnlyStates;
            for (int sample{}; sample < fallbackOnlyStateSamples; ++sample) {
                const auto selected{state.table->SelectADecayChannel(nominalMass)};
                ++fallbackOnlyStateSelections;
                if (selected == nullptr or not isFallbackChannel(state, selected)) {
                    if (fallbackOnlyStateFailures < 5) {
                        Mustard::MasterPrintLn("{}: fallback-only state '{}' selected {} at nominal mass {:.17g} instead of fallback.",
                                               testName, state.name, describeChannel(selected), nominalMass);
                    }
                    ++fallbackOnlyStateFailures;
                }
            }
            continue;
        }
        const auto candidateMasses{fallbackOnlyOpenCandidateMasses(state)};
        for (auto&& parentMass : std::as_const(candidateMasses)) {
            if (not anyFallbackOpen(state, parentMass) or anyNonFallbackOpen(state, parentMass)) {
                continue;
            }
            ++fallbackOnlyMassStates;
            for (int sample{}; sample < fallbackOnlyMassSamples; ++sample) {
                const auto selected{state.table->SelectADecayChannel(parentMass)};
                ++fallbackOnlyMassSelections;
                if (selected == nullptr or not isFallbackChannel(state, selected)) {
                    if (fallbackOnlyMassFailures < 5) {
                        Mustard::MasterPrintLn("{}: fallback-only-open mass selection for '{}' at {:.17g} returned {} instead of fallback.",
                                               testName, state.name, parentMass, describeChannel(selected));
                    }
                    ++fallbackOnlyMassFailures;
                }
            }
            break;
        }
        const auto nominalMass{state.particle->GetPDGMass()};
        if (not anyNonFallbackOpen(state, nominalMass)) {
            continue;
        }
        ++nominalBaseStates;
        if (anyFallbackOpen(state, nominalMass)) {
            ++nominalFallbackOpenStates;
        }
        for (int sample{}; sample < nominalBaseSamples; ++sample) {
            const auto selected{state.table->SelectADecayChannel(nominalMass)};
            ++nominalBaseSelections;
            if (selected == nullptr or isFallbackChannel(state, selected) or not isNonFallbackChannel(state, selected)) {
                if (nominalBaseFailures < 5) {
                    Mustard::MasterPrintLn("{}: nominal base+fallback selection for '{}' at mass {:.17g} returned {} instead of a base channel.",
                                           testName, state.name, nominalMass, describeChannel(selected));
                }
                ++nominalBaseFailures;
            }
        }
    }
    const auto installedFallbackFailures{fallbackOnlyMassFailures + nominalBaseFailures + fallbackOnlyStateFailures};
    if (not CheckCondition(fallbackOnlyMassStates > 0 and nominalBaseStates > 0 and nominalFallbackOpenStates > 0 and fallbackOnlyStates > 0 and
                               installedFallbackFailures == 0,
                           fmt::format("installed fallback selection check: {} fallback-only-open states ({} selections, {} failures), "
                                       "{} nominal base+fallback states ({} fallback open, {} selections, {} failures), "
                                       "{} fallback-only states ({} selections, {} failures)",
                                       fallbackOnlyMassStates, fallbackOnlyMassSelections, fallbackOnlyMassFailures,
                                       nominalBaseStates, nominalFallbackOpenStates, nominalBaseSelections, nominalBaseFailures,
                                       fallbackOnlyStates, fallbackOnlyStateSelections, fallbackOnlyStateFailures))) {
        return false;
    }
    Mustard::MasterPrintLn("{}: installed fallback selection verified: {} fallback-only-open states ({} selections), "
                           "{} nominal base+fallback states ({} fallback open, {} selections), {} fallback-only states ({} selections).",
                           testName, fallbackOnlyMassStates, fallbackOnlyMassSelections,
                           nominalBaseStates, nominalFallbackOpenStates, nominalBaseSelections,
                           fallbackOnlyStates, fallbackOnlyStateSelections);

    const auto technicalFallbackWeight{[] {
        for (auto&& channel : PDGHadronDecayData::ChannelTable()) {
            if (channel.channelType == ChannelType::TechnicalFallback) {
                return channel.branchingRatio;
            }
        }
        for (auto&& channel : FixedG4HadronDecayTableData::ChannelTable()) {
            if (channel.channelType == ChannelType::TechnicalFallback and channel.branchingRatio < 1.0) {
                return channel.branchingRatio;
            }
        }
        return 0.0;
    }()};
    if (not CheckCondition(technicalFallbackWeight > 0.0 and technicalFallbackWeight < 1.0,
                           fmt::format("Header technical fallback weight {:.17g} is outside (0, 1)", technicalFallbackWeight))) {
        return false;
    }
    const G4String syntheticParentName{"J/psi"};
    if (not CheckCondition(FindDecayParticle(syntheticParentName) != nullptr,
                           "J/psi is unavailable for the synthetic fallback-selection check")) {
        return false;
    }
    // Synthetic base+fallback table with the header fallback weight: the base
    // channel is closed at zero mass and open above its pi+ pi0 threshold.
    {
        G4DecayTable mixedTable{};
        PhaseSpaceDecayChannel* fallbackChannel{
            new PhaseSpaceDecayChannel{syntheticParentName, 1.0, {"gamma", "gamma"}}
        };
        PhaseSpaceDecayChannel* baseChannel{
            new PhaseSpaceDecayChannel{syntheticParentName, 0.5, {"pi+", "pi0"}}
        };
        mixedTable.Insert(fallbackChannel);
        mixedTable.Insert(baseChannel);
        if (not CheckCondition(mixedTable.entries() == 2 and mixedTable.GetDecayChannel(0) == fallbackChannel and
                                   mixedTable.GetDecayChannel(1) == baseChannel,
                               "Synthetic fallback table did not keep the fallback-first insertion order")) {
            return false;
        }
        mixedTable.GetDecayChannel(0)->SetBR(technicalFallbackWeight);
        mixedTable.GetDecayChannel(1)->SetBR(1.0 - technicalFallbackWeight);
        const auto baseDaughter0{baseChannel->GetDaughter(0)};
        const auto baseDaughter1{baseChannel->GetDaughter(1)};
        if (not CheckCondition(baseDaughter0 != nullptr and baseDaughter1 != nullptr,
                               "Synthetic base channel has an unresolved daughter")) {
            return false;
        }
        const auto baseThreshold{baseDaughter0->GetPDGMass() + baseDaughter1->GetPDGMass()};
        constexpr double syntheticLowMass{0.0};
        const auto syntheticHighMass{baseThreshold + 500.0};
        if (not CheckCondition(fallbackChannel->IsOKWithParentMass(syntheticLowMass) and
                                   not baseChannel->IsOKWithParentMass(syntheticLowMass) and
                                   fallbackChannel->IsOKWithParentMass(syntheticHighMass) and
                                   baseChannel->IsOKWithParentMass(syntheticHighMass),
                               fmt::format("Synthetic base threshold {:.17g} does not bracket the low/high test masses", baseThreshold))) {
            return false;
        }
        constexpr int lowMassSamples{1000};
        int lowMassFailures{};
        for (int sample{}; sample < lowMassSamples; ++sample) {
            if (mixedTable.SelectADecayChannel(syntheticLowMass) != fallbackChannel) {
                ++lowMassFailures;
            }
        }
        if (not CheckCondition(lowMassFailures == 0,
                               fmt::format("Synthetic fallback table selected a non-fallback channel {} times at low mass", lowMassFailures))) {
            return false;
        }
        constexpr int highMassSamples{100'000};
        int highMassFallbackSelections{};
        int highMassInvalidSelections{};
        for (int sample{}; sample < highMassSamples; ++sample) {
            const auto selected{mixedTable.SelectADecayChannel(syntheticHighMass)};
            if (selected == fallbackChannel) {
                ++highMassFallbackSelections;
            } else if (selected != baseChannel) {
                ++highMassInvalidSelections;
            }
        }
        if (not CheckCondition(highMassFallbackSelections == 0 and highMassInvalidSelections == 0,
                               fmt::format("Synthetic base+fallback table selected fallback {} times and invalid channels {} times out of {} high-mass selections",
                                           highMassFallbackSelections, highMassInvalidSelections, highMassSamples))) {
            return false;
        }
        Mustard::MasterPrintLn("{}: synthetic base+fallback table (header fallback weight {:.17g}) selected fallback at low mass ({}/{}), "
                               "base at high mass ({}/{}).",
                               testName, technicalFallbackWeight, lowMassSamples - lowMassFailures, lowMassSamples,
                               highMassSamples - highMassFallbackSelections - highMassInvalidSelections, highMassSamples);
    }
    {
        G4DecayTable fallbackOnlyTable{};
        PhaseSpaceDecayChannel* fallbackChannel{
            new PhaseSpaceDecayChannel{syntheticParentName, 1.0, {"gamma", "gamma"}}
        };
        fallbackOnlyTable.Insert(fallbackChannel);
        fallbackOnlyTable.GetDecayChannel(0)->SetBR(1.0);
        constexpr int fallbackOnlySamples{1000};
        int failures{};
        for (int sample{}; sample < fallbackOnlySamples; ++sample) {
            if (fallbackOnlyTable.SelectADecayChannel(0.0) != fallbackChannel) {
                ++failures;
            }
        }
        if (not CheckCondition(failures == 0,
                               fmt::format("Synthetic fallback-only table selected a non-fallback channel {} times", failures))) {
            return false;
        }
        Mustard::MasterPrintLn("{}: synthetic fallback-only table selected fallback in {}/{} selections.",
                               testName, fallbackOnlySamples - failures, fallbackOnlySamples);
    }
    return true;
}

} // namespace TestHadronDecaySection

} // namespace

TestHadronDecay::TestHadronDecay() :
    TestHadronDecay{"TestHadronDecay", "Test the generated hadron decay tables and spin physics with FTFP_BERT.", "FTFP_BERT"} {}

TestHadronDecay::TestHadronDecay(std::string name, std::string description, std::string physicsList) :
    Subprogram{std::move(name), std::move(description)},
    fPhysicsList{std::move(physicsList)} {}

auto TestHadronDecay::Main(int argc, char* argv[]) const -> int {
    Mustard::CLI::MonteCarloCLI<> cli;
    Mustard::Env::MPIMonteCarloEnv env{argc, argv, cli};
    const auto testName{Name()};

    using namespace TestHadronDecaySection;

    G4HadronicParameters::Instance()->SetEnableBCParticles(true);
    G4RunManager runManager{};
    runManager.SetVerboseLevel(0);
    G4PhysListFactory factory{};
    const auto physicsList{factory.GetReferencePhysList(G4String{fPhysicsList})};
    if (not CheckCondition(physicsList != nullptr, fmt::format("Cannot build physics list '{}'", fPhysicsList))) {
        return EXIT_FAILURE;
    }
    runManager.SetUserInitialization(physicsList);
    physicsList->ConstructParticle();
    if (not CheckCondition(G4HadronicParameters::Instance()->EnableBCParticles(), "Bc particle construction must be enabled")) {
        return EXIT_FAILURE;
    }

    if (not CheckCondition(PDGHadronDecayData::StateCount() == 346 and PDGHadronDecayData::ChannelCount() == 4866,
                           fmt::format("generated header has {}/{} states/channels, expected 346/4866", PDGHadronDecayData::StateCount(), PDGHadronDecayData::ChannelCount())) or
        not CheckCondition(FixedG4HadronDecayTableData::StateCount() == 48 and FixedG4HadronDecayTableData::ChannelCount() == 213,
                           fmt::format("fixed G4-default header has {}/{} states/channels, expected 48/213", FixedG4HadronDecayTableData::StateCount(), FixedG4HadronDecayTableData::ChannelCount()))) {
        return EXIT_FAILURE;
    }
    const auto targeted{TargetStateNames()};
    if (not CheckCondition(ssize(targeted) == 394, fmt::format("expected 394 targeted states, found {}", ssize(targeted)))) {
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
        not CheckCondition(untouchedBaseline == 28, fmt::format("expected 28 untouched G4-default tables in the baseline, found {}", untouchedBaseline)) or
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
        not CheckHeaderTables(FixedG4HadronDecayTableData::StateTable(), FixedG4HadronDecayTableData::ChannelTable(), false)) {
        return EXIT_FAILURE;
    }
    if (not CountDecayIntegrity(static_cast<int>(expectedLiveTables))) {
        return EXIT_FAILURE;
    }
    if (not CheckBreitWignerDistribution(testName) or
        not CheckSyntheticPhaseSpaceDecays(testName) or
        not CheckInstalledPhaseSpaceDecays(testName)) {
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
    if (not CheckCondition(piPlus != nullptr and piMinus != nullptr and proton != nullptr, "Not all of pi+, pi-, and proton are defined") or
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
                           "Missing pi+/pi-/D+ spin setup")) {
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
                                   fmt::format("The {} decay did not kill the parent", particle->GetParticleName()))) {
                return false;
            }
            if (change->GetNumberOfSecondaries() != 2) {
                continue;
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
        return CheckCondition(checked > 0, fmt::format("No {} -> mu nu polarization event was sampled", particle->GetParticleName()));
    };
    if (not testPionPolarization(piPlus, piPlusProcess, true) or not testPionPolarization(piMinus, piMinusProcess, false)) {
        return EXIT_FAILURE;
    }

    // More than two daughters: HadronDecayMakeSpin must keep the default zero polarization.
    int multiBodyMuonEvents{};
    for (int i{}; i < 300; ++i) {
        const auto change{DecayOnce(*dPlusProcess, dPlus, dPlus->GetPDGMass())};
        if (not CheckCondition(change != nullptr and change->GetTrackStatus() == fStopAndKill,
                               "The D+ spin decay did not kill the parent")) {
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
                                       "A >2-daughter spin decay set a nonzero muon polarization")) {
                    return EXIT_FAILURE;
                }
                ++multiBodyMuonEvents;
            }
        }
    }
    if (not CheckCondition(multiBodyMuonEvents > 0, "No >2-daughter D+ decay with a muon was sampled")) {
        return EXIT_FAILURE;
    }
    Mustard::MasterPrintLn("{}: >2-daughter D+ decays with zero muon polarization checked: {}.", testName, multiBodyMuonEvents);

    if (not CheckFallbackSelection(testName)) {
        return EXIT_FAILURE;
    }

    // Missing-daughter stage: remove a daughter unique to one target parent and
    // verify that an isolated installer skips that parent (and the removed
    // daughter itself when it is a target state), keeps the skipped tables,
    // warns, and restores the other tables.
    const auto candidate{FindMissingDaughterCandidate()};
    if (not CheckCondition(candidate.has_value(), "Could not find a header daughter unique to one target parent")) {
        return EXIT_FAILURE;
    }
    const auto parentName{candidate->parent};
    const auto daughterName{candidate->daughter};
    const auto daughterIsTargeted{targeted.contains(daughterName)};
    const auto skippedTargets{daughterIsTargeted ? 2 : 1};
    Mustard::MasterPrintLn("{}: missing-daughter test removes '{}'{}, expects whole-parent skip of '{}' and {} skipped target state(s).",
                           testName, daughterName, daughterIsTargeted ? " (itself a target state)" : "", parentName, skippedTargets);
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
    if (not CheckCondition(daughterParticle != nullptr, fmt::format("Missing-daughter candidate '{}' is not defined in the particle table", daughterName))) {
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

    const auto handlerBefore{stateManager->GetExceptionHandler()};
    HadronDecayInstaller isolatedInstaller{};
    std::vector<WarningRecorder::Entry> warningEntries{};
    {
        ScopedExceptionRecorder recorder{};
        isolatedInstaller.Install();
        warningEntries = recorder.Entries();
    }
    if (not CheckCondition(stateManager->GetExceptionHandler() == handlerBefore,
                           "Missing-daughter install did not restore the Geant4 exception handler")) {
        return EXIT_FAILURE;
    }
    const auto afterIsolated{SnapshotDecayTables()};
    isolatedInstaller.Status();

    int warningCount{};
    bool skippedStateWarning{};
    bool nonWarning{};
    for (auto&& entry : std::as_const(warningEntries)) {
        if (entry.severity == JustWarning) {
            ++warningCount;
            if (entry.description.find(fmt::format("Skipped {} expected state(s)", skippedTargets)) != std::string::npos) {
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
        if (daughterIsTargeted and name == daughterName) {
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
    const auto expectedReplacedTargets{ssize(targeted) - skippedTargets};
    const auto expectedIsolatedUntouched{untouchedBaseline - (daughterHadDecayTable and not daughterIsTargeted ? 1 : 0)};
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
                           PDGHadronDecayData::StateCount(), FixedG4HadronDecayTableData::StateCount(), untouchedBaseline);
    Mustard::MasterPrintLn("{}: {} tables verified; PreInit-disable/Idle-enable lifecycle, four UI commands, Bc-first build, "
                           "missing-daughter whole-parent skip, 12 spin hadrons and polarization checks passed.",
                           testName, fPhysicsList);
    return EXIT_SUCCESS;
}

} // namespace Mustard::Testing
