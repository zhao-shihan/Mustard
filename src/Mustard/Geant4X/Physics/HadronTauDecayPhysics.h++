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

#include "Mustard/Geant4X/Physics/HadronDecayPhysics.h++"
#include "Mustard/Geant4X/Physics/TauDecayPhysics.h++"

#include "G4VPhysicsConstructor.hh"

namespace Mustard::Geant4X::inline Physics {

/// @brief Composite physics constructor applying both hadron and tau decay tables.
///
/// `ConstructParticle` installs the hadron decay tables first and the tau
/// decay tables second. `ConstructProcess` forwards to both; neither replaces
/// the Geant4 `Decay` process. The `/Mustard/Physics/HadronDecay/` UI commands
/// of the owned `HadronDecayPhysics` remain available. Register it in a
/// physics list that already provides the reference particle construction and
/// the Geant4 `Decay` process.
class HadronTauDecayPhysics : public G4VPhysicsConstructor {
public:
    explicit HadronTauDecayPhysics(int verbose);

    /// @brief Apply the owned hadron and tau decay physics constructors.
    auto ConstructParticle() -> void override;
    /// @brief Forward process construction to the owned physics constructors.
    auto ConstructProcess() -> void override;

    /// @brief Return the owned hadron decay physics constructor.
    auto HadronDecay() -> auto& { return fHadronDecay; }
    /// @brief Return the owned hadron decay physics constructor.
    auto HadronDecay() const -> const auto& { return fHadronDecay; }
    /// @brief Return the owned tau decay physics constructor.
    auto TauDecay() -> auto& { return fTauDecay; }
    /// @brief Return the owned tau decay physics constructor.
    auto TauDecay() const -> const auto& { return fTauDecay; }

private:
    HadronDecayPhysics fHadronDecay;
    TauDecayPhysics fTauDecay;
};

} // namespace Mustard::Geant4X::inline Physics
