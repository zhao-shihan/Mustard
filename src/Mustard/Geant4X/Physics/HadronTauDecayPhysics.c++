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

#include "Mustard/Geant4X/Physics/HadronTauDecayPhysics.h++"

namespace Mustard::Geant4X::inline Physics {

HadronTauDecayPhysics::HadronTauDecayPhysics(int verbose) :
    G4VPhysicsConstructor{"HadronTauDecayPhysics"},
    fHadronDecay{verbose},
    fTauDecay{verbose} {
    verboseLevel = verbose;
}

auto HadronTauDecayPhysics::ConstructParticle() -> void {
    fHadronDecay.SetVerboseLevel(verboseLevel);
    fTauDecay.SetVerboseLevel(verboseLevel);
    fHadronDecay.ConstructParticle();
    fTauDecay.ConstructParticle();
}

auto HadronTauDecayPhysics::ConstructProcess() -> void {
    fHadronDecay.SetVerboseLevel(verboseLevel);
    fTauDecay.SetVerboseLevel(verboseLevel);
    fHadronDecay.ConstructProcess();
    fTauDecay.ConstructProcess();
}

} // namespace Mustard::Geant4X::inline Physics
