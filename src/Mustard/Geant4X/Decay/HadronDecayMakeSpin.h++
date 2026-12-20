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

#pragma once

#include "G4Decay.hh"

namespace Mustard::Geant4X::inline Decay {

/// @brief Decay-with-spin process for hadrons with a two-body muon-neutrino channel.
/// Only the two-body P -> mu nu channel polarizes the muon as in
/// G4PionDecayMakeSpin::DaughterPolarization. Every other channel keeps the
/// default zero polarization, including muon-neutrino decays with more than two
/// daughters. The process keeps the Geant4 `DECAY_PionMakeSpin` subtype of the
/// pion process it replaces, is particle-agnostic, and is installed by
/// HadronDecayMakeSpinPhysics.
class HadronDecayMakeSpin : public G4Decay {
public:
    HadronDecayMakeSpin();

protected:
    auto DaughterPolarization(const G4Track& track, G4DecayProducts* products) -> void override;

private:
    static auto MuonPolarization(const G4Track& track, G4DecayProducts& products) -> void;
};

} // namespace Mustard::Geant4X::inline Decay
