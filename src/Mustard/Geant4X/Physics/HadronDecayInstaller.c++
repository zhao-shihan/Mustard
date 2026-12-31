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
#include "Mustard/Geant4X/Physics/HadronDecayData/FixedG4HadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/PDGHadronDecayData.h++"
#include "Mustard/Geant4X/Physics/HadronDecayInstaller.h++"

#include "G4BaryonConstructor.hh"
#include "G4BosonConstructor.hh"
#include "G4DalitzDecayChannel.hh"
#include "G4DecayTable.hh"
#include "G4KL3DecayChannel.hh"
#include "G4LeptonConstructor.hh"
#include "G4MesonConstructor.hh"
#include "G4NeutronBetaDecayChannel.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4PionRadiativeDecayChannel.hh"
#include "G4ShortLivedConstructor.hh"
#include "G4String.hh"
#include "G4VDecayChannel.hh"

#include "gsl/gsl"

#include "fmt/format.h"

#include <array>
#include <iterator>
#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace Mustard::Geant4X::inline Physics {

HadronDecayInstaller::HadronDecayInstaller(int verbose) {
    EnsureParticles();
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    struct PendingTable {
        G4ParticleDefinition* particle;
        std::unique_ptr<G4DecayTable> table;
    };
    std::vector<PendingTable> pending;
    const auto buildStates{[&](auto&& states, const auto& channels) -> bool {
        const std::span<const ChannelData> channelSpan{channels};
        for (auto&& state : std::as_const(states)) {
            Expects(state.firstChannel >= 0);
            Expects(state.channelCount > 0);
            Expects(state.firstChannel + state.channelCount <= ssize(channelSpan));
            const auto particle{particleTable->FindParticle(G4String{state.parentName})};
            if (particle == nullptr) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.HadronDecayInstaller.StateNotFound",
                    fmt::format("State '{}' is not defined in the particle table.", state.parentName));
                return false;
            }
            const auto stateChannels{channelSpan.subspan(state.firstChannel, state.channelCount)};
            const auto daughterLimit{state.shortLived ? HadronDecayDataCommon::ShortLivedDecayMaxDaughters() : HadronDecayDataCommon::PhaseSpaceMaxDaughters()};
            auto table{BuildDecayTable(*particle, stateChannels, daughterLimit, verbose)};
            if (table == nullptr) {
                return false;
            }
            pending.push_back({particle, std::move(table)});
        }
        return true;
    }};
    if (not buildStates(PDGHadronDecayData::StateTable(), PDGHadronDecayData::ChannelTable()) or
        not buildStates(FixedG4HadronDecayData::StateTable(), FixedG4HadronDecayData::ChannelTable())) {
        return;
    }
    for (auto&& entry : pending) {
        delete entry.particle->GetDecayTable();
        entry.particle->SetDecayTable(entry.table.release());
    }
}

auto HadronDecayInstaller::EnsureParticles() -> void {
    G4BosonConstructor::ConstructParticle();
    G4LeptonConstructor::ConstructParticle();
    G4MesonConstructor::ConstructParticle();
    G4BaryonConstructor::ConstructParticle();
    G4ShortLivedConstructor::ConstructParticle();
}

auto HadronDecayInstaller::BuildDecayTable(const G4ParticleDefinition& parent, std::span<const ChannelData> channels,
                                           int daughterLimit, int verbose) -> std::unique_ptr<G4DecayTable> {
    static_assert(PhaseSpaceDecayChannel::MaxDaughters() == HadronDecayDataCommon::PhaseSpaceMaxDaughters());
    Expects(daughterLimit >= 2);
    Expects(daughterLimit <= HadronDecayDataCommon::PhaseSpaceMaxDaughters());
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    const auto& parentName{parent.GetParticleName()};
    auto table{std::make_unique<G4DecayTable>()};
    for (int i{}; i < ssize(channels); ++i) {
        const auto& channelData{channels[i]};
        const auto daughterCount{channelData.daughterCount};
        Expects(daughterCount >= 2);
        Expects(daughterCount <= daughterLimit);
        std::array<std::string_view, HadronDecayDataCommon::PhaseSpaceMaxDaughters()> daughterNames{};
        for (int j{}; j < daughterCount; ++j) {
            daughterNames[j] = channelData.daughterName[j];
            if (particleTable->FindParticle(G4String{daughterNames[j]}) == nullptr) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.HadronDecayInstaller.DaughterNotFound",
                    fmt::format(
                        "Daughter '{}' of state '{}' is not defined in the particle table.",
                        daughterNames[j], parentName));
                return nullptr;
            }
        }
        const auto temporaryBR{1.0 - static_cast<double>(i) / ssize(channels)};
        std::unique_ptr<G4VDecayChannel> channel;
        switch (channelData.channelClass) {
        case ChannelClass::PhaseSpace:
            channel = std::make_unique<PhaseSpaceDecayChannel>(parentName, temporaryBR, std::span{daughterNames}.first(daughterCount), verbose);
            break;
        case ChannelClass::KL3:
            Expects(daughterCount == 3);
            channel = std::make_unique<G4KL3DecayChannel>(parentName, temporaryBR, G4String{daughterNames[0]}, G4String{daughterNames[1]}, G4String{daughterNames[2]});
            break;
        case ChannelClass::Dalitz:
            Expects(daughterCount == 3);
            channel = std::make_unique<G4DalitzDecayChannel>(parentName, temporaryBR, G4String{daughterNames[1]}, G4String{daughterNames[2]});
            break;
        case ChannelClass::NeutronBeta:
            Expects(daughterCount == 3);
            channel = std::make_unique<G4NeutronBetaDecayChannel>(parentName, temporaryBR);
            break;
        case ChannelClass::PionRadiative:
            Expects(daughterCount == 3);
            channel = std::make_unique<G4PionRadiativeDecayChannel>(parentName, temporaryBR);
            break;
        [[unlikely]] default:
            Exception<FatalException>(
                "Mustard.HadronDecayInstaller.UnknownChannelClass",
                fmt::format("State '{}' has an unknown channel class.", parentName));
            return nullptr;
        }
        Ensures(channel != nullptr);
        channel->SetVerboseLevel(verbose);
        Ensures(channel->GetParent() == &parent);
        table->Insert(channel.release());
    }
    Ensures(table->entries() == ssize(channels));
    for (int i{}; i < ssize(channels); ++i) {
        table->GetDecayChannel(i)->SetBR(channels[i].branchingRatio);
    }
    return table;
}

} // namespace Mustard::Geant4X::inline Physics
