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

#include "Mustard/Geant4X/DecayChannel/PhaseSpaceDecayChannel.h++"
#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Physics/TauDecayData/PDGTauDecayData.h++"
#include "Mustard/Geant4X/Physics/TauDecayInstaller.h++"

#include "G4DecayTable.hh"
#include "G4EmBuilder.hh"
#include "G4LeptonConstructor.hh"
#include "G4MesonConstructor.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4ShortLivedConstructor.hh"
#include "G4String.hh"
#include "G4TauLeptonicDecayChannel.hh"
#include "G4TauMinus.hh"
#include "G4TauPlus.hh"
#include "G4VDecayChannel.hh"

#include "gsl/gsl"

#include "fmt/format.h"

#include <array>
#include <iterator>
#include <memory>
#include <span>
#include <string_view>
#include <utility>

namespace Mustard::Geant4X::inline Physics {

TauDecayInstaller::TauDecayInstaller(int verbose) {
    EnsureParticles();
    const auto tauMinus{G4TauMinus::Definition()};
    const auto tauPlus{G4TauPlus::Definition()};
    auto tauMinusTable{BuildDecayTable(*tauMinus, false, verbose)};
    if (tauMinusTable == nullptr) {
        return;
    }
    auto tauPlusTable{BuildDecayTable(*tauPlus, true, verbose)};
    if (tauPlusTable == nullptr) {
        return;
    }
    delete tauMinus->GetDecayTable();
    tauMinus->SetDecayTable(tauMinusTable.release());
    delete tauPlus->GetDecayTable();
    tauPlus->SetDecayTable(tauPlusTable.release());
}

auto TauDecayInstaller::EnsureParticles() -> void {
    G4EmBuilder::ConstructMinimalEmSet();
    G4LeptonConstructor::ConstructParticle();
    G4MesonConstructor::ConstructParticle();
    G4ShortLivedConstructor::ConstructParticle();
}

auto TauDecayInstaller::BuildDecayTable(const G4ParticleDefinition& tau, bool tauPlus, int verbose) -> std::unique_ptr<G4DecayTable> {
    static_assert(ssize(PDGTauDecayData::ChannelData{}.daughterName) <= PhaseSpaceDecayChannel::MaxDaughters());
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    const std::string_view parentName{tau.GetParticleName()};
    auto table{std::make_unique<G4DecayTable>()};
    const auto channels{PDGTauDecayData::ChannelTable()};
    for (auto&& channel : std::as_const(channels)) {
        const auto daughterCount{channel.daughterCount};
        Expects(daughterCount >= 2);
        Expects(daughterCount <= ssize(channel.daughterName));
        std::array<std::string_view, PhaseSpaceDecayChannel::MaxDaughters()> daughterNames{};
        for (int i{}; i < daughterCount; ++i) {
            const auto name{channel.daughterName[i]};
            const auto particle{particleTable->FindParticle(G4String{name})};
            if (particle == nullptr) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.TauDecayInstaller.DaughterNotFound",
                    fmt::format(
                        "Daughter '{}' of state '{}' is not defined in the particle table.",
                        name, parentName));
                return nullptr;
            }
            if (not tauPlus) {
                daughterNames[i] = name;
                continue;
            }
            const auto antiparticle{particleTable->FindAntiParticle(particle)};
            if (antiparticle == nullptr) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.TauDecayInstaller.AntiparticleNotFound",
                    fmt::format("The antiparticle of '{}' is not defined in the particle table.", name));
                return nullptr;
            }
            daughterNames[i] = antiparticle->GetParticleName();
        }
        std::unique_ptr<G4VDecayChannel> decayChannel;
        switch (channel.channelClass) {
        case PDGTauDecayData::ChannelClass::TauLeptonic:
            Expects(daughterCount == 3);
            decayChannel = std::make_unique<G4TauLeptonicDecayChannel>(
                G4String{parentName}, channel.branchingRatio, G4String{daughterNames[0]});
            decayChannel->SetVerboseLevel(verbose);
            break;
        case PDGTauDecayData::ChannelClass::PhaseSpace:
            decayChannel = std::make_unique<PhaseSpaceDecayChannel>(
                parentName, channel.branchingRatio, std::span{daughterNames}.first(daughterCount), verbose);
            break;
        [[unlikely]] default:
            Exception<FatalException>(
                "Mustard.TauDecayInstaller.UnknownChannelClass",
                fmt::format("Channel of {} has an unknown channel class.", parentName));
            return nullptr;
        }
        Ensures(decayChannel != nullptr);
        Ensures(decayChannel->GetParent() == &tau);
        for (int j{}; j < daughterCount; ++j) {
            if (decayChannel->GetDaughter(j) == nullptr) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.TauDecayInstaller.DaughterNotFound",
                    fmt::format(
                        "Daughter '{}' of state '{}' is not defined in the particle table.",
                        decayChannel->GetDaughterName(j), parentName));
                return nullptr;
            }
        }
        table->Insert(decayChannel.release());
    }
    Ensures(table->entries() == PDGTauDecayData::ChannelCount());
    return table;
}

} // namespace Mustard::Geant4X::inline Physics
