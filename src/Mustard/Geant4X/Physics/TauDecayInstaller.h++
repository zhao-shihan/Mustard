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

#include <memory>

class G4DecayTable;
class G4ParticleDefinition;

namespace Mustard::Geant4X::inline Physics {

/// @brief Builds and installs the reconstructed PDG 2026 tau decay tables.
///
/// Constructing an installer ensures the required particle definitions exist,
/// builds both `tau-` and `tau+` tables from `PDGTauDecayData`, and replaces
/// the live decay tables. The `tau+` table is obtained by Geant4 antiparticle
/// lookup. Missing daughter particles in the particle table are fatal errors.
/// The previous tables are deleted; the original Geant4 tables are not retained.
///
/// The installer acts on the global particle table and supports one table per
/// process (Mustard's serial run manager or one table per MPI process); a
/// multithreaded run manager with per-worker particle tables is not supported.
/// It requires the particle table to be ready for PDG lookups, which is the case
/// inside a physics-list `ConstructParticle()` call after the physics list is
/// attached to `G4RunManager`.
class TauDecayInstaller {
public:
    /// @brief Construct the installer and install the tau decay tables.
    /// @param verbose Geant4 verbose level for the constructed decay channels.
    explicit TauDecayInstaller(int verbose = 0);

private:
    static auto EnsureParticles() -> void;
    static auto BuildDecayTable(const G4ParticleDefinition& tau, bool tauPlus, int verbose) -> std::unique_ptr<G4DecayTable>;
};

} // namespace Mustard::Geant4X::inline Physics
