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

#include "G4VPhysicsConstructor.hh"

#include <array>
#include <string_view>

namespace Mustard::Geant4X::inline Physics {

/// @brief Physics constructor installing `MesonDecayMakeSpin`.
/// The process is installed for the charged pions, kaons and D, Ds, B and Bc
/// mesons, which have a two-body muon-neutrino channel. It replaces their
/// `Decay` process (for pions, the spin-decay process of `G4SpinDecayPhysics`),
/// so each of them keeps exactly one decay process, and leaves every other
/// particle untouched. Register it after the physics that creates the meson
/// definitions and their decay tables.
class MesonDecayMakeSpinPhysics final : public G4VPhysicsConstructor {
public:
    explicit MesonDecayMakeSpinPhysics(int verbose);

    /// @brief Nothing to do: the meson definitions are created by the reference-list decay physics.
    auto ConstructParticle() -> void override {}
    auto ConstructProcess() -> void override;

private:
    constexpr static std::array<std::string_view, 12> fgMesonList{
        "pi+", "pi-", "kaon+", "kaon-", "D+", "D-", "Ds+", "Ds-", "B+", "B-", "Bc+", "Bc-"};
};

} // namespace Mustard::Geant4X::inline Physics
