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

#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"

#include <memory>
#include <span>

class G4DecayTable;
class G4ParticleDefinition;

namespace Mustard::Geant4X::inline Physics {

/// @brief Builds and installs the generated and fixed G4-default hadron decay tables.
///
/// Constructing an installer ensures the required particle definitions exist,
/// builds all tables from `PDGHadronDecayData` and `FixedG4HadronDecayData`,
/// and replaces the live decay tables. The previous tables are deleted; the
/// original Geant4 tables are not retained.
///
/// The installer acts on the global particle table and supports one table per
/// process (Mustard's serial run manager or one table per MPI process); a
/// multithreaded run manager with per-worker particle tables is not supported.
/// Use it before the run starts, typically from a physics-list constructor.
class HadronDecayInstaller {
public:
    /// @brief Construct the installer and install the hadron decay tables.
    /// @param verbose Geant4 verbose level for the constructed decay channels.
    explicit HadronDecayInstaller(int verbose = 0);

private:
    static auto EnsureParticles() -> void;
    static auto BuildDecayTable(const G4ParticleDefinition& parent, std::span<const ChannelData> channels,
                                int daughterLimit, int verbose) -> std::unique_ptr<G4DecayTable>;
};

} // namespace Mustard::Geant4X::inline Physics
