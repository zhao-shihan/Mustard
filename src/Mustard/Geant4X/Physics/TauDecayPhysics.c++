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
#include "Mustard/Geant4X/Physics/TauDecayPhysics.h++"

#include "G4DecayTable.hh"
#include "G4EmBuilder.hh"
#include "G4LeptonConstructor.hh"
#include "G4MesonConstructor.hh"
#include "G4ParticleDefinition.hh"
#include "G4ShortLivedConstructor.hh"
#include "G4String.hh"
#include "G4TauLeptonicDecayChannel.hh"
#include "G4TauMinus.hh"
#include "G4TauPlus.hh"
#include "G4VDecayChannel.hh"

#include "fmt/format.h"

#include <array>
#include <iterator>
#include <memory>
#include <span>
#include <string_view>

namespace Mustard::Geant4X::inline Physics {

TauDecayPhysics::TauDecayPhysics(int verbose) :
    G4VPhysicsConstructor{"TauDecayPhysics"} {
    verboseLevel = verbose;
}

auto TauDecayPhysics::ConstructParticle() -> void {
    G4EmBuilder::ConstructMinimalEmSet();
    G4LeptonConstructor::ConstructParticle();
    G4MesonConstructor::ConstructParticle();
    G4ShortLivedConstructor::ConstructParticle();

    const auto ReplaceDecayTable{[this](G4ParticleDefinition& tau, bool tauPlus) {
        auto decay{BuildDecayTable(tau, tauPlus)};
        if (not decay) [[unlikely]] {
            return;
        }
        delete tau.GetDecayTable();
        tau.SetDecayTable(decay.release());
    }};
    ReplaceDecayTable(*G4TauMinus::Definition(), false);
    ReplaceDecayTable(*G4TauPlus::Definition(), true);
}

auto TauDecayPhysics::BuildDecayTable(const G4ParticleDefinition& tau, bool tauPlus) const -> std::unique_ptr<G4DecayTable> {
    static_assert(ssize(PDGTauDecayData::ChannelData{}.daughterName) <= PhaseSpaceDecayChannel::MaxDaughters());
    const std::string_view parentName{tau.GetParticleName()};
    auto table{std::make_unique<G4DecayTable>()};
    const auto channels{PDGTauDecayData::ChannelTable()};
    for (int i{}; i < ssize(channels); ++i) {
        const auto& channel{channels[i]};
        const auto daughterCount{channel.daughterCount};
        if (daughterCount < 2 or daughterCount > ssize(channel.daughterName)) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.TauDecayPhysics.InvalidDaughterCount",
                fmt::format(
                    "Decay channel {} of {} has {} daughters; expected 2 to {}.",
                    i, parentName, daughterCount, ssize(channel.daughterName)));
            return nullptr;
        }
        std::array<std::string_view, PhaseSpaceDecayChannel::MaxDaughters()> daughterNames{};
        for (int j{}; j < daughterCount; ++j) {
            const auto name{channel.daughterName[j]};
            daughterNames[j] = tauPlus ? ConjugateParticleName(name) : name;
        }
        std::unique_ptr<G4VDecayChannel> decayChannel;
        switch (channel.channelClass) {
        case PDGTauDecayData::ChannelClass::PhaseSpace:
            decayChannel = std::make_unique<PhaseSpaceDecayChannel>(
                parentName, channel.branchingRatio, std::span{daughterNames}.first(daughterCount), verboseLevel);
            break;
        case PDGTauDecayData::ChannelClass::TauLeptonic:
            if (daughterCount != 3) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.TauDecayPhysics.InvalidDaughterCount",
                    fmt::format(
                        "Tau leptonic decay channel {} of {} has {} daughters; expected 3.",
                        i, parentName, daughterCount));
                return nullptr;
            }
            decayChannel = std::make_unique<G4TauLeptonicDecayChannel>(
                G4String{parentName}, channel.branchingRatio, G4String{daughterNames[0]});
            decayChannel->SetVerboseLevel(verboseLevel);
            break;
        default:
            [[unlikely]] Exception<FatalException>(
                "Mustard.TauDecayPhysics.UnknownChannelClass",
                fmt::format(
                    "Decay channel {} of {} has an unknown channel class.",
                    i, parentName));
            return nullptr;
        }
        for (int j{}; j < daughterCount; ++j) {
            if (decayChannel->GetDaughter(j) == nullptr) [[unlikely]] {
                Exception<FatalException>(
                    "Mustard.TauDecayPhysics.UnresolvedDaughter",
                    fmt::format(
                        "Cannot resolve daughter '{}' of decay channel {} of {}.",
                        channel.daughterName[j], i, parentName));
                return nullptr;
            }
        }
        table->Insert(decayChannel.release());
    }
    if (table->entries() != PDGTauDecayData::ChannelCount()) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.TauDecayPhysics.ChannelCountMismatch",
            fmt::format(
                "Built {} channels for {}, expected {}.",
                table->entries(), parentName, PDGTauDecayData::ChannelCount()));
        return nullptr;
    }
    return table;
}

auto TauDecayPhysics::ConjugateParticleName(std::string_view particleName) -> std::string_view {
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
    if (particleName != "gamma" and particleName != "pi0" and particleName != "kaon0S" and
        particleName != "kaon0L" and particleName != "eta" and particleName != "omega" and
        particleName != "phi") [[unlikely]] {
        Exception<FatalException>(
            "Mustard.TauDecayPhysics.UnknownConjugateParticle",
            fmt::format("Cannot conjugate unknown particle '{}'.", particleName));
        return {};
    }
    return particleName;
}

} // namespace Mustard::Geant4X::inline Physics
