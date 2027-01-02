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

#include "Mustard/Geant4X/Physics/TauDecayPhysics.h++"

namespace Mustard::Geant4X::inline Physics {

TauDecayPhysics::TauDecayPhysics(int verbose) :
    G4VPhysicsConstructor{"TauDecayPhysics"},
    fInstaller{} {
    verboseLevel = verbose;
}

auto TauDecayPhysics::ConstructParticle() -> void {
    if (not fInstaller) {
        fInstaller.emplace(verboseLevel);
    }
}

} // namespace Mustard::Geant4X::inline Physics
