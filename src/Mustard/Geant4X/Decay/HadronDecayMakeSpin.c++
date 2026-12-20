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

#include "Mustard/Geant4X/Decay/HadronDecayMakeSpin.h++"

#include "G4AntiNeutrinoMu.hh"
#include "G4DecayProcessType.hh"
#include "G4DecayProducts.hh"
#include "G4DynamicParticle.hh"
#include "G4MuonMinus.hh"
#include "G4MuonPlus.hh"
#include "G4NeutrinoMu.hh"
#include "G4ParticleDefinition.hh"
#include "G4ThreeVector.hh"
#include "G4Track.hh"

#include "muc/math"

namespace Mustard::Geant4X::inline Decay {

HadronDecayMakeSpin::HadronDecayMakeSpin() :
    G4Decay{"Decay"} {
    SetProcessSubType(static_cast<int>(DECAY_PionMakeSpin));
}

auto HadronDecayMakeSpin::DaughterPolarization(const G4Track& track, G4DecayProducts* products) -> void {
    if (products == nullptr) [[unlikely]] {
        return;
    }
    MuonPolarization(track, *products);
}

auto HadronDecayMakeSpin::MuonPolarization(const G4Track& track, G4DecayProducts& products) -> void {
    // Only a two-body P -> mu nu decay has a defined polarization relation here.
    // Longer cascades keep the default zero polarization instead of an invented
    // uniform direction.
    if (products.entries() != 2) {
        return;
    }
    const auto muPlus{G4MuonPlus::Definition()};
    const auto muMinus{G4MuonMinus::Definition()};
    const auto neutrinoMu{G4NeutrinoMu::Definition()};
    const auto antiNeutrinoMu{G4AntiNeutrinoMu::Definition()};

    G4DynamicParticle* muon{};
    double muonEnergy{};
    double neutrinoEnergy{};
    G4ThreeVector pMu{};
    G4ThreeVector pNu{};
    for (int i{}; i < products.entries(); ++i) {
        auto&& secondary{products[i]};
        const auto secondaryDefinition{secondary->GetDefinition()};
        if (secondaryDefinition == muPlus or secondaryDefinition == muMinus) {
            muon = secondary;
            muonEnergy = secondary->GetTotalEnergy();
            pMu = secondary->GetMomentum();
        } else if (secondaryDefinition == neutrinoMu or secondaryDefinition == antiNeutrinoMu) {
            neutrinoEnergy = secondary->GetTotalEnergy();
            pNu = secondary->GetMomentum();
        }
    }
    if (muon == nullptr or muonEnergy == 0 or neutrinoEnergy == 0) {
        return;
    }

    const auto parentMass{products.GetParentParticle()->GetMass()};
    const auto muonMass{muon->GetDefinition()->GetPDGMass()};
    pMu *= pMu.dot(pNu) / (muonEnergy + muonMass) - neutrinoEnergy;
    pNu *= muonMass;
    auto spin{2 / (muc::pow(parentMass, 2) - muc::pow(muonMass, 2)) * (pMu + pNu)};
    if (track.GetDynamicParticle()->GetCharge() < 0) {
        spin = -spin;
    }
    spin = spin.unit();
    muon->SetPolarization(spin.x(), spin.y(), spin.z());
}

} // namespace Mustard::Geant4X::inline Decay
