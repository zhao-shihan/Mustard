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

#include <memory>
#include <string_view>

class G4DecayTable;
class G4ParticleDefinition;

namespace Mustard::Geant4X::inline Physics {

/// @brief Physics constructor installing the reconstructed PDG 2026 tau decay tables.
///
/// The tau- table contains the 48 reconstructed channels in `PDGTauDecayData`. Leptonic
/// channels (tau -> e nu nu and tau -> mu nu nu) use
/// `G4TauLeptonicDecayChannel`; all other channels use
/// `Mustard::Geant4X::PhaseSpaceDecayChannel`. The tau+ table is obtained by
/// charge conjugation of the tau- daughters. The Geant4 `Decay` process is
/// left in place, so `ConstructProcess` is intentionally a no-op; the physics
/// list must still provide that process, for example through `G4DecayPhysics`
/// or a reference physics list.
///
/// `ConstructParticle` constructs the minimal electromagnetic set, leptons,
/// mesons and short-lived mesons before replacing the tau decay tables, so it
/// does not depend on being registered after the reference decay physics.
/// Register it after `HadronDecayPhysics` when both are used, or use
/// `HadronTauDecayPhysics` to apply both together.
class TauDecayPhysics : public G4VPhysicsConstructor {
public:
    explicit TauDecayPhysics(int verbose);

    /// @brief Build and install the tau decay tables.
    auto ConstructParticle() -> void override;
    /// @brief Nothing to do: the Geant4 `Decay` process is kept.
    auto ConstructProcess() -> void override {}

private:
    auto BuildDecayTable(const G4ParticleDefinition& tau, bool tauPlus) const -> std::unique_ptr<G4DecayTable>;
    static auto ConjugateParticleName(std::string_view particleName) -> std::string_view;
};

} // namespace Mustard::Geant4X::inline Physics
