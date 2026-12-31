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

#include "Mustard/Geant4X/Physics/HadronDecayInstaller.h++"

#include "G4VPhysicsConstructor.hh"

#include <optional>

namespace Mustard::Geant4X::inline Physics {

/// @brief Physics constructor installing the generated and fixed G4-default hadron decay tables.
///
/// The table construction and installation live in `HadronDecayInstaller`;
/// this class is only the Geant4 physics-list adapter. `ConstructParticle`
/// lazily constructs the installer with this constructor's verbose level.
/// `ConstructProcess` is intentionally a no-op because the Geant4 `Decay`
/// process remains in place. Register this constructor after the reference
/// decay physics and before `HadronDecayMakeSpinPhysics`.
class HadronDecayPhysics : public G4VPhysicsConstructor {
public:
    explicit HadronDecayPhysics(int verbose);

    auto ConstructParticle() -> void override;
    /// @brief Nothing to do: the Geant4 `Decay` process is kept.
    auto ConstructProcess() -> void override {}

private:
    std::optional<HadronDecayInstaller> fInstaller;
};

} // namespace Mustard::Geant4X::inline Physics
