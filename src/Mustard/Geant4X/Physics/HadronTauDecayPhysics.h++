// -*- C++ -*-
//
// Copyright (C) 2020-2027  Shihan Zhao and contributors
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
#include "Mustard/Geant4X/Physics/TauDecayInstaller.h++"

#include "G4VPhysicsConstructor.hh"

#include <optional>

namespace Mustard::Geant4X::inline Physics {

/// @brief Composite physics constructor applying both hadron and tau decay tables.
///
/// `ConstructParticle` lazily constructs the owned hadron and tau installers;
/// both installers receive this constructor's verbose level.
/// `ConstructProcess` is intentionally a no-op because the Geant4 `Decay`
/// process remains in place; the physics list must still provide that process,
/// for example through `G4DecayPhysics` or a reference physics list.
class HadronTauDecayPhysics : public G4VPhysicsConstructor {
public:
    explicit HadronTauDecayPhysics(int verbose);

    auto ConstructParticle() -> void override;
    /// @brief Nothing to do: the Geant4 `Decay` process is kept.
    auto ConstructProcess() -> void override {}

private:
    std::optional<HadronDecayInstaller> fHadronDecay;
    std::optional<TauDecayInstaller> fTauDecay;
};

} // namespace Mustard::Geant4X::inline Physics
