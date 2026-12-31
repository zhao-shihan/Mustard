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
#include "Mustard/Geant4X/DecayChannel/PhaseSpaceDecayChannel.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/PDGHadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronTauDecayPhysics.h++"
#include "Mustard/Geant4X/Physics/TauDecayData/PDGTauDecayData.h++"
#include "Mustard/Geant4X/Physics/TauDecayInstaller.h++"
#include "Mustard/Geant4X/Physics/TauDecayPhysics.h++"
#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/IO/Print.h++"
#include "Mustard/Testing/TestTauDecay/TestTauDecay.h++"

#include "G4DecayProducts.hh"
#include "G4DecayTable.hh"
#include "G4DynamicParticle.hh"
#include "G4LorentzVector.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4PhaseSpaceDecayChannel.hh"
#include "G4RunManager.hh"
#include "G4StateManager.hh"
#include "G4TauLeptonicDecayChannel.hh"
#include "G4VDecayChannel.hh"
#include "G4VExceptionHandler.hh"
#include "G4VModularPhysicsList.hh"

#include "fmt/format.h"

#include <cmath>
#include <cstdlib>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <source_location>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Mustard::Testing {

namespace {

namespace TestTauDecaySection {

using Mustard::Geant4X::HadronTauDecayPhysics;
using Mustard::Geant4X::PDGHadronDecayData;
using Mustard::Geant4X::PDGTauDecayData;
using Mustard::Geant4X::PhaseSpaceDecayChannel;
using Mustard::Geant4X::StateData;
using Mustard::Geant4X::TauDecayInstaller;
using Mustard::Geant4X::TauDecayPhysics;
using ChannelClass = PDGTauDecayData::ChannelClass;
using ChannelData = PDGTauDecayData::ChannelData;

auto CheckCondition(bool condition, std::string_view message, const std::source_location& location = std::source_location::current()) -> bool {
    if (not condition) {
        PrintError(fmt::format("Check failed: {}{}", message, message.ends_with('.') ? "" : "."), location);
    }
    return condition;
}

class WarningRecorder : public G4VExceptionHandler {
public:
    struct Entry {
        std::string code;
        G4ExceptionSeverity severity;
        std::string description;
    };

    auto Notify(const char*, const char* exceptionCode, G4ExceptionSeverity severity, const char* description) -> bool override {
        fEntries.push_back({exceptionCode != nullptr ? exceptionCode : "",
                            severity,
                            description != nullptr ? description : ""});
        return false;
    }
    auto Entries() const -> const auto& { return fEntries; }

private:
    std::vector<Entry> fEntries;
};

/// @brief RAII guard that installs a WarningRecorder as the Geant4 exception
///        handler and restores the previous handler on scope exit.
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

auto CheckSingleFatal(const std::vector<WarningRecorder::Entry>& entries, std::string_view expectedCode, std::string_view expectedText,
                      const std::source_location& location = std::source_location::current()) -> bool {
    if (not CheckCondition(ssize(entries) == 1, fmt::format("Expected exactly one G4 exception, got {}", ssize(entries)), location)) {
        return false;
    }
    const auto& entry{entries.front()};
    if (not CheckCondition(entry.severity == FatalException, "Expected a FatalException", location) or
        not CheckCondition(entry.code == expectedCode,
                           fmt::format("Expected exception code '{}', got '{}'", expectedCode, entry.code), location) or
        not CheckCondition(std::string_view{entry.description}.find(expectedText) != std::string_view::npos,
                           fmt::format("Expected exception message to mention '{}', got '{}'", expectedText, entry.description), location)) {
        return false;
    }
    return true;
}

auto ConjugateParticleName(std::string_view particleName) -> std::string_view {
    if (particleName == "e-") {
        return "e+";
    }
    if (particleName == "e+") {
        return "e-";
    }
    if (particleName == "mu-") {
        return "mu+";
    }
    if (particleName == "mu+") {
        return "mu-";
    }
    if (particleName == "nu_e") {
        return "anti_nu_e";
    }
    if (particleName == "anti_nu_e") {
        return "nu_e";
    }
    if (particleName == "nu_mu") {
        return "anti_nu_mu";
    }
    if (particleName == "anti_nu_mu") {
        return "nu_mu";
    }
    if (particleName == "nu_tau") {
        return "anti_nu_tau";
    }
    if (particleName == "anti_nu_tau") {
        return "nu_tau";
    }
    if (particleName == "pi-") {
        return "pi+";
    }
    if (particleName == "pi+") {
        return "pi-";
    }
    if (particleName == "kaon-") {
        return "kaon+";
    }
    if (particleName == "kaon+") {
        return "kaon-";
    }
    if (particleName == "kaon0") {
        return "anti_kaon0";
    }
    if (particleName == "anti_kaon0") {
        return "kaon0";
    }
    if (particleName == "gamma" or particleName == "pi0" or particleName == "kaon0S" or
        particleName == "kaon0L" or particleName == "eta" or particleName == "omega" or
        particleName == "phi") {
        return particleName;
    }
    return {};
}

auto FindChannel(std::span<const ChannelData> channels, std::initializer_list<std::string_view> daughters) -> const ChannelData* {
    for (auto&& channel : std::as_const(channels)) {
        if (channel.daughterCount != ssize(daughters)) {
            continue;
        }
        bool matched{true};
        int i{};
        for (auto&& daughter : std::as_const(daughters)) {
            matched = matched and channel.daughterName[i] == daughter;
            ++i;
        }
        if (matched) {
            return &channel;
        }
    }
    return nullptr;
}

auto CheckDataTable(std::string_view testName) -> bool {
    if (not CheckCondition(PDGTauDecayData::ChannelCount() == 48,
                           fmt::format("tau data has {} channels, expected 48", PDGTauDecayData::ChannelCount()))) {
        return false;
    }
    const auto channels{PDGTauDecayData::ChannelTable()};
    int phaseSpaceCount{};
    int tauLeptonicCount{};
    double sumBR{};
    double previousBR{2.0};
    for (int i{}; i < ssize(channels); ++i) {
        const auto& channel{channels[i]};
        if (not CheckCondition(channel.daughterCount >= 2 and channel.daughterCount <= ssize(channel.daughterName),
                               fmt::format("tau channel {} has {} daughters", i, channel.daughterCount))) {
            return false;
        }
        if (not CheckCondition(channel.branchingRatio > 0 and channel.branchingRatio <= 1,
                               fmt::format("tau channel {} has BR {:.17g}", i, channel.branchingRatio))) {
            return false;
        }
        if (not CheckCondition(channel.branchingRatio <= previousBR,
                               fmt::format("tau channels are not ordered by descending BR at channel {}", i))) {
            return false;
        }
        previousBR = channel.branchingRatio;
        sumBR += channel.branchingRatio;
        for (int j{}; j < ssize(channel.daughterName); ++j) {
            const auto populated{channel.daughterName[j] != std::string_view{}};
            if (not CheckCondition(j < channel.daughterCount ? populated : not populated,
                                   fmt::format("tau channel {} has an invalid daughter slot {}", i, j))) {
                return false;
            }
        }
        if (not CheckCondition(channel.daughterName[channel.daughterCount - 1] == "nu_tau",
                               fmt::format("tau channel {} does not end with nu_tau", i))) {
            return false;
        }
        if (channel.channelClass == ChannelClass::TauLeptonic) {
            ++tauLeptonicCount;
            if (not CheckCondition(channel.daughterCount == 3 and
                                       (channel.daughterName[0] == "e-" or channel.daughterName[0] == "mu-"),
                                   fmt::format("tau channel {} has an invalid leptonic daughter list", i))) {
                return false;
            }
            if (channel.daughterName[0] == "e-") {
                if (not CheckCondition(channel.daughterName[1] == "anti_nu_e" and
                                           channel.daughterName[2] == "nu_tau",
                                       fmt::format("tau channel {} has an invalid electron daughter list", i))) {
                    return false;
                }
            } else {
                if (not CheckCondition(channel.daughterName[1] == "anti_nu_mu" and
                                           channel.daughterName[2] == "nu_tau",
                                       fmt::format("tau channel {} has an invalid muon daughter list", i))) {
                    return false;
                }
            }
        } else if (channel.channelClass == ChannelClass::PhaseSpace) {
            ++phaseSpaceCount;
        } else {
            if (not CheckCondition(false, fmt::format("tau channel {} has an unknown channel class", i))) {
                return false;
            }
        }
    }
    if (not CheckCondition(std::abs(sumBR - 1.0) < 1.0e-15,
                           fmt::format("tau data branching fractions sum to {:.17g}", sumBR))) {
        return false;
    }
    const auto electronLeptonicChannel{FindChannel(channels, {"e-", "anti_nu_e", "nu_tau"})};
    const auto muonLeptonicChannel{FindChannel(channels, {"mu-", "anti_nu_mu", "nu_tau"})};
    if (not CheckCondition(tauLeptonicCount == 2 and phaseSpaceCount == 46 and
                               electronLeptonicChannel != nullptr and muonLeptonicChannel != nullptr,
                           fmt::format("tau data has {} leptonic and {} phase-space channels, expected 2 and 46",
                                       tauLeptonicCount, phaseSpaceCount))) {
        return false;
    }
    const auto mainChannel{FindChannel(channels, {"pi-", "pi0", "nu_tau"})};
    const auto piPi0Pi0Channel{FindChannel(channels, {"pi-", "pi0", "pi0", "nu_tau"})};
    const auto piPiPiChannel{FindChannel(channels, {"pi-", "pi+", "pi-", "nu_tau"})};
    const auto phiKChannel{FindChannel(channels, {"phi", "kaon-", "nu_tau"})};
    if (not CheckCondition(mainChannel != nullptr and piPi0Pi0Channel != nullptr and
                               piPiPiChannel != nullptr and phiKChannel != nullptr,
                           "tau data is missing a reference channel")) {
        return false;
    }
    if (not CheckCondition(std::abs(piPi0Pi0Channel->branchingRatio / mainChannel->branchingRatio -
                                    0.092589929 / 0.254930936) < 1.0e-14 and
                               std::abs(piPiPiChannel->branchingRatio / mainChannel->branchingRatio -
                                        0.08986007 / 0.254930936) < 1.0e-14 and
                               std::abs(phiKChannel->branchingRatio / mainChannel->branchingRatio -
                                        3.67400149309e-05 / 0.254930936) < 1.0e-14,
                           "tau data relative branching fractions do not match the PDG 2026 values")) {
        return false;
    }
    Mustard::MasterPrintLn(
        "{}: PDG 2026 tau- table has {} channels ({} phase space, {} leptonic), normalized BR sum {:.17g}.",
        testName, PDGTauDecayData::ChannelCount(), phaseSpaceCount, tauLeptonicCount, sumBR);
    return true;
}

auto CheckTauTable(std::string_view testName, const G4ParticleDefinition& parent, bool tauPlus) -> bool {
    const std::string_view expectedParentName{tauPlus ? "tau+" : "tau-"};
    if (not CheckCondition(std::string_view{parent.GetParticleName()} == expectedParentName,
                           fmt::format("particle is '{}', expected '{}'", parent.GetParticleName(), expectedParentName))) {
        return false;
    }
    const auto table{parent.GetDecayTable()};
    if (not CheckCondition(table != nullptr, fmt::format("{} has no decay table", expectedParentName))) {
        return false;
    }
    if (not CheckCondition(table->entries() == PDGTauDecayData::ChannelCount(),
                           fmt::format("{} has {} channels, expected {}", expectedParentName,
                                       table->entries(), PDGTauDecayData::ChannelCount()))) {
        return false;
    }
    double sumBR{};
    double previousBR{2.0};
    const auto channelTable{PDGTauDecayData::ChannelTable()};
    const auto parentMass{parent.GetPDGMass()};
    for (int i{}; i < table->entries(); ++i) {
        const auto channel{table->GetDecayChannel(i)};
        const auto& data{channelTable[i]};
        if (not CheckCondition(channel != nullptr, fmt::format("{} channel {} is null", expectedParentName, i))) {
            return false;
        }
        if (not CheckCondition(std::string_view{channel->GetParentName()} == expectedParentName,
                               fmt::format("{} channel {} has parent '{}'", expectedParentName, i, channel->GetParentName()))) {
            return false;
        }
        if (not CheckCondition(channel->GetBR() == data.branchingRatio,
                               fmt::format("{} channel {} has BR {:.17g}, expected {:.17g}", expectedParentName, i,
                                           channel->GetBR(), data.branchingRatio))) {
            return false;
        }
        if (not CheckCondition(channel->GetBR() <= previousBR,
                               fmt::format("{} channel {} breaks descending BR order", expectedParentName, i))) {
            return false;
        }
        previousBR = channel->GetBR();
        sumBR += channel->GetBR();
        if (not CheckCondition(channel->GetNumberOfDaughters() == data.daughterCount,
                               fmt::format("{} channel {} has {} daughters, expected {}", expectedParentName, i,
                                           channel->GetNumberOfDaughters(), data.daughterCount))) {
            return false;
        }
        const auto leptonChannel{dynamic_cast<const G4TauLeptonicDecayChannel*>(channel)};
        const auto phaseSpaceChannel{dynamic_cast<const PhaseSpaceDecayChannel*>(channel)};
        const auto g4PhaseSpaceChannel{dynamic_cast<const G4PhaseSpaceDecayChannel*>(channel)};
        const auto expectedLeptonic{data.channelClass == ChannelClass::TauLeptonic};
        if (not CheckCondition((leptonChannel != nullptr) == expectedLeptonic and
                                   (phaseSpaceChannel != nullptr) == not expectedLeptonic and
                                   g4PhaseSpaceChannel == nullptr,
                               fmt::format("{} channel {} has the wrong decay channel class",
                                           expectedParentName, i))) {
            return false;
        }
        if (not CheckCondition(channel->IsOKWithParentMass(parentMass),
                               fmt::format("{} channel {} is not open at the nominal tau mass", expectedParentName, i))) {
            return false;
        }
        for (int j{}; j < data.daughterCount; ++j) {
            const auto expectedDaughter{tauPlus ? ConjugateParticleName(data.daughterName[j]) : data.daughterName[j]};
            if (not CheckCondition(std::string_view{channel->GetDaughterName(j)} == expectedDaughter,
                                   fmt::format("{} channel {} daughter {} is '{}', expected '{}'", expectedParentName, i,
                                               j, channel->GetDaughterName(j), expectedDaughter))) {
                return false;
            }
            const auto daughter{channel->GetDaughter(j)};
            if (not CheckCondition(daughter != nullptr and
                                       std::string_view{daughter->GetParticleName()} == expectedDaughter,
                                   fmt::format("{} channel {} daughter {} ('{}') is not resolved", expectedParentName, i,
                                               j, expectedDaughter))) {
                return false;
            }
        }
    }
    if (not CheckCondition(std::abs(sumBR - 1.0) < 1.0e-8,
                           fmt::format("{} BR sum is {:.17g}", expectedParentName, sumBR))) {
        return false;
    }
    constexpr int nSelection{1000};
    int selected{};
    for (int i{}; i < nSelection; ++i) {
        if (table->SelectADecayChannel(parentMass) != nullptr) {
            ++selected;
        }
    }
    if (not CheckCondition(selected == nSelection,
                           fmt::format("{} selected a null channel {}/{} times", expectedParentName,
                                       nSelection - selected, nSelection))) {
        return false;
    }
    Mustard::MasterPrintLn("{}: {} has {} channels, BR sum {:.17g}, and selected a channel {}/{} times.",
                           testName, expectedParentName, table->entries(), sumBR, selected, nSelection);
    return true;
}

auto CheckChannelVerbose(const G4ParticleDefinition& parent, int verbose) -> bool {
    const auto table{parent.GetDecayTable()};
    if (not CheckCondition(table != nullptr, fmt::format("{} has no decay table", parent.GetParticleName()))) {
        return false;
    }
    for (int i{}; i < table->entries(); ++i) {
        const auto channel{table->GetDecayChannel(i)};
        if (not CheckCondition(channel != nullptr, fmt::format("{} channel {} is null", parent.GetParticleName(), i))) {
            return false;
        }
        if (not CheckCondition(channel->GetVerboseLevel() == verbose,
                               fmt::format("{} channel {} has verbose level {}, expected {}", parent.GetParticleName(), i,
                                           channel->GetVerboseLevel(), verbose))) {
            return false;
        }
    }
    return true;
}

auto CheckTauKinematics(std::string_view testName, const G4ParticleDefinition& parent) -> bool {
    const auto table{parent.GetDecayTable()};
    if (not CheckCondition(table != nullptr, fmt::format("{} has no decay table", parent.GetParticleName()))) {
        return false;
    }
    const auto parentMass{parent.GetPDGMass()};
    int checked{};
    for (int i{}; i < table->entries(); ++i) {
        const auto channel{table->GetDecayChannel(i)};
        if (not CheckCondition(channel != nullptr, fmt::format("{} channel {} is null", parent.GetParticleName(), i))) {
            return false;
        }
        std::unique_ptr<G4DecayProducts> products{channel->DecayIt(parentMass)};
        if (not CheckCondition(products != nullptr and products->entries() == channel->GetNumberOfDaughters(),
                               fmt::format("{} channel {} produced {} products, expected {}", parent.GetParticleName(), i,
                                           products == nullptr ? -1 : products->entries(),
                                           channel->GetNumberOfDaughters()))) {
            return false;
        }
        G4LorentzVector sum{};
        for (int j{}; j < products->entries(); ++j) {
            const auto product{(*products)[j]};
            if (not CheckCondition(product != nullptr and product->GetDefinition() != nullptr,
                                   fmt::format("{} channel {} produced a null daughter at {}", parent.GetParticleName(), i, j))) {
                return false;
            }
            const auto momentum{product->Get4Momentum()};
            if (not CheckCondition(std::isfinite(momentum.e()) and std::isfinite(momentum.x()) and
                                       std::isfinite(momentum.y()) and std::isfinite(momentum.z()),
                                   fmt::format("{} channel {} produced a non-finite momentum at {}", parent.GetParticleName(), i, j))) {
                return false;
            }
            sum += momentum;
        }
        if (not CheckCondition(std::abs(sum.e() - parentMass) <= 1.0e-6 * parentMass and
                                   sum.vect().mag() <= 1.0e-6 * parentMass,
                               fmt::format("{} channel {} violates 4-momentum conservation: E={} |p|={} parent={}",
                                           parent.GetParticleName(), i, sum.e(), sum.vect().mag(), parentMass))) {
            return false;
        }
        ++checked;
    }
    Mustard::MasterPrintLn("{}: {} kinematics checked for {}/{} channels.", testName, parent.GetParticleName(),
                           checked, table->entries());
    return true;
}

auto FindHadronState(std::string_view parentName) -> const StateData* {
    const auto states{PDGHadronDecayData::StateTable()};
    for (auto&& state : std::as_const(states)) {
        if (state.parentName == parentName) {
            return &state;
        }
    }
    return nullptr;
}

auto CheckHadronTable(std::string_view testName, const G4ParticleDefinition& parent) -> bool {
    const auto state{FindHadronState(std::string_view{parent.GetParticleName()})};
    if (not CheckCondition(state != nullptr, fmt::format("no generated hadron state '{}'", parent.GetParticleName()))) {
        return false;
    }
    const auto table{parent.GetDecayTable()};
    if (not CheckCondition(table != nullptr, fmt::format("{} has no decay table", parent.GetParticleName()))) {
        return false;
    }
    if (not CheckCondition(table->entries() == state->channelCount,
                           fmt::format("{} has {} channels, expected {}", parent.GetParticleName(),
                                       table->entries(), state->channelCount))) {
        return false;
    }
    const auto channels{PDGHadronDecayData::ChannelTable()};
    for (int i{}; i < table->entries(); ++i) {
        const auto channel{table->GetDecayChannel(i)};
        const auto& data{channels[state->firstChannel + i]};
        if (not CheckCondition(channel != nullptr and channel->GetBR() == data.branchingRatio and
                                   channel->GetNumberOfDaughters() == data.daughterCount,
                               fmt::format("{} channel {} does not match the generated hadron table",
                                           parent.GetParticleName(), i))) {
            return false;
        }
    }
    Mustard::MasterPrintLn("{}: {} has the generated hadron table with {} channels.",
                           testName, parent.GetParticleName(), table->entries());
    return true;
}

} // namespace TestTauDecaySection

} // namespace

TestTauDecay::TestTauDecay() :
    Subprogram{"TestTauDecay", "Test the PDG 2026 tau decay tables and HadronTauDecayPhysics."} {}

auto TestTauDecay::Main(int argc, char* argv[]) const -> int {
    Mustard::CLI::MonteCarloCLI<> cli;
    Mustard::Env::MPIMonteCarloEnv env{argc, argv, cli};
    const auto testName{Name()};

    using namespace TestTauDecaySection;

    G4RunManager runManager{};
    runManager.SetVerboseLevel(0);
    runManager.SetUserInitialization(new G4VModularPhysicsList);

    if (not CheckDataTable(testName)) {
        return EXIT_FAILURE;
    }

    const auto particleTable{G4ParticleTable::GetParticleTable()};
    TauDecayInstaller{};
    const auto tauMinus{particleTable->FindParticle("tau-")};
    const auto tauPlus{particleTable->FindParticle("tau+")};
    if (not CheckCondition(tauMinus != nullptr and tauPlus != nullptr, "tau particles are not defined")) {
        return EXIT_FAILURE;
    }
    if (not CheckTauTable(testName, *tauMinus, false) or not CheckTauTable(testName, *tauPlus, true)) {
        return EXIT_FAILURE;
    }
    if (not CheckTauKinematics(testName, *tauMinus) or not CheckTauKinematics(testName, *tauPlus)) {
        return EXIT_FAILURE;
    }

    TauDecayPhysics tauDecayPhysics{1};
    const auto tauMinusBeforeWrapper{tauMinus->GetDecayTable()};
    const auto tauPlusBeforeWrapper{tauPlus->GetDecayTable()};
    tauDecayPhysics.ConstructParticle();
    if (not CheckCondition(tauMinus->GetDecayTable() != tauMinusBeforeWrapper and
                               tauPlus->GetDecayTable() != tauPlusBeforeWrapper,
                           "TauDecayPhysics did not replace the tau decay tables")) {
        return EXIT_FAILURE;
    }
    const auto installedTauMinusTable{tauMinus->GetDecayTable()};
    const auto installedTauPlusTable{tauPlus->GetDecayTable()};
    tauDecayPhysics.ConstructParticle();
    if (not CheckCondition(tauMinus->GetDecayTable() == installedTauMinusTable and
                               tauPlus->GetDecayTable() == installedTauPlusTable,
                           "TauDecayPhysics reinstalled the decay tables on a repeated ConstructParticle")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(CheckChannelVerbose(*tauMinus, 1) and CheckChannelVerbose(*tauPlus, 1),
                           "TauDecayPhysics did not propagate its verbose level to the tau channels")) {
        return EXIT_FAILURE;
    }
    if (not CheckTauTable(testName, *tauMinus, false) or not CheckTauTable(testName, *tauPlus, true)) {
        return EXIT_FAILURE;
    }

    const auto piPlus{particleTable->FindParticle("pi+")};
    if (not CheckCondition(piPlus != nullptr, "pi+ is not defined")) {
        return EXIT_FAILURE;
    }
    const auto piPlusTableBefore{piPlus->GetDecayTable()};
    const auto tauMinusTableBefore{tauMinus->GetDecayTable()};
    HadronTauDecayPhysics composite{1};
    composite.ConstructParticle();
    if (not CheckCondition(piPlus->GetDecayTable() != piPlusTableBefore,
                           "HadronTauDecayPhysics did not replace the pi+ decay table")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(tauMinus->GetDecayTable() != tauMinusTableBefore,
                           "HadronTauDecayPhysics did not replace the tau- decay table")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(CheckChannelVerbose(*tauMinus, 1) and CheckChannelVerbose(*tauPlus, 1),
                           "HadronTauDecayPhysics did not propagate its verbose level to the tau channels")) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(CheckChannelVerbose(*piPlus, 1),
                           "HadronTauDecayPhysics did not propagate its verbose level to the hadron channels")) {
        return EXIT_FAILURE;
    }
    const auto piPlusTable{piPlus->GetDecayTable()};
    const auto tauMinusTable{tauMinus->GetDecayTable()};
    composite.ConstructParticle();
    if (not CheckCondition(piPlus->GetDecayTable() == piPlusTable and tauMinus->GetDecayTable() == tauMinusTable,
                           "HadronTauDecayPhysics reinstalled the decay tables on a repeated ConstructParticle")) {
        return EXIT_FAILURE;
    }
    if (not CheckHadronTable(testName, *piPlus) or
        not CheckTauTable(testName, *tauMinus, false) or not CheckTauTable(testName, *tauPlus, true)) {
        return EXIT_FAILURE;
    }
    composite.ConstructProcess();
    if (not CheckCondition(piPlus->GetDecayTable() == piPlusTable and tauMinus->GetDecayTable() == tauMinusTable,
                           "HadronTauDecayPhysics::ConstructProcess changed the decay tables")) {
        return EXIT_FAILURE;
    }

    // Fail-closed stages: each failed installer must report the exact fatal
    // exception and leave both existing tau decay tables untouched.
    const auto electronMinus{particleTable->FindParticle("e-")};
    const auto electronPlus{particleTable->FindParticle("e+")};
    if (not CheckCondition(electronMinus != nullptr and electronPlus != nullptr and
                               tauMinus->GetDecayTable() != nullptr and tauPlus->GetDecayTable() != nullptr,
                           "Tau fail-closed test could not find its particles")) {
        return EXIT_FAILURE;
    }
    const auto tauMinusBeforeFailure{tauMinus->GetDecayTable()};
    const auto tauPlusBeforeFailure{tauPlus->GetDecayTable()};
    const auto checkTauTablesUnchanged{[&]() -> bool {
        return CheckCondition(tauMinus->GetDecayTable() == tauMinusBeforeFailure and
                                  tauPlus->GetDecayTable() == tauPlusBeforeFailure,
                              "A failed tau installer changed existing tau decay tables");
    }};

    // Missing daughter in the tau- table.
    if (not CheckCondition(particleTable->Remove(electronMinus) == electronMinus and
                               particleTable->FindParticle("e-") == nullptr,
                           "Could not remove e- from the particle table")) {
        return EXIT_FAILURE;
    }
    if (not CheckSingleFatal(RecordExceptions([] { TauDecayInstaller{}; }),
                             "Mustard.TauDecayInstaller.DaughterNotFound", "e-") or
        not checkTauTablesUnchanged()) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(particleTable->Insert(electronMinus) == electronMinus,
                           "Could not restore e- to the particle table")) {
        return EXIT_FAILURE;
    }

    // Missing antiparticle for the tau+ table.
    if (not CheckCondition(particleTable->Remove(electronPlus) == electronPlus and
                               particleTable->FindParticle("e+") == nullptr,
                           "Could not remove e+ from the particle table")) {
        return EXIT_FAILURE;
    }
    if (not CheckSingleFatal(RecordExceptions([] { TauDecayInstaller{}; }),
                             "Mustard.TauDecayInstaller.AntiparticleNotFound", "The antiparticle of 'e-'") or
        not checkTauTablesUnchanged()) {
        return EXIT_FAILURE;
    }
    if (not CheckCondition(particleTable->Insert(electronPlus) == electronPlus,
                           "Could not restore e+ to the particle table")) {
        return EXIT_FAILURE;
    }

    Mustard::MasterPrintLn("{}: tau installer fail-closed paths and verbose propagation verified.", testName);
    Mustard::MasterPrintLn("{}: HadronTauDecayPhysics applied both hadron and tau decay tables.", testName);
    return EXIT_SUCCESS;
}

} // namespace Mustard::Testing
