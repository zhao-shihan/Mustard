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

#include "Mustard/Geant4X/Decay/MesonDecayMakeSpin.h++"
#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Physics/MesonDecayMakeSpinPhysics.h++"

#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4ProcessManager.hh"
#include "G4ProcessTable.hh"
#include "G4String.hh"

#include "fmt/format.h"

namespace Mustard::Geant4X::inline Physics {

MesonDecayMakeSpinPhysics::MesonDecayMakeSpinPhysics(int verbose) :
    G4VPhysicsConstructor{"MesonDecayMakeSpinPhysics"} {
    verboseLevel = verbose;
}

auto MesonDecayMakeSpinPhysics::ConstructProcess() -> void {
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    const auto processTable{G4ProcessTable::GetProcessTable()};
    const auto decayMakeSpin{new MesonDecayMakeSpin};
    const auto registerDecayMakeSpin{[&](G4ParticleDefinition* particle) {
        const auto manager{particle->GetProcessManager()};
        if (manager == nullptr) {
            return;
        }
        if (const auto decay{processTable->FindProcess("Decay", particle)}) {
            manager->RemoveProcess(decay);
        }
        manager->AddProcess(decayMakeSpin);
        manager->SetProcessOrdering(decayMakeSpin, idxPostStep);
        manager->SetProcessOrdering(decayMakeSpin, idxAtRest);
    }};
    // The charged mesons with a two-body muon-neutrino channel.
    for (auto&& meson : fgMesonList) {
        const auto particle{particleTable->FindParticle(G4String{meson})};
        if (particle == nullptr) [[unlikely]] {
            Exception<FatalException>(fmt::format("Meson '{}' is not defined in the particle table.", meson));
        }
        registerDecayMakeSpin(particle);
    }
}

} // namespace Mustard::Geant4X::inline Physics
