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

#include "Mustard/Geant4X/Decay/HadronDecayMakeSpin.h++"
#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Physics/HadronDecayMakeSpinPhysics.h++"

#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4ProcessManager.hh"
#include "G4ProcessTable.hh"
#include "G4String.hh"

#include "fmt/format.h"

#include <algorithm>

namespace Mustard::Geant4X::inline Physics {

HadronDecayMakeSpinPhysics::HadronDecayMakeSpinPhysics(int verbose) :
    G4VPhysicsConstructor{"HadronDecayMakeSpinPhysics"} {
    verboseLevel = verbose;
}

auto HadronDecayMakeSpinPhysics::ConstructProcess() -> void {
    const auto particleTable{G4ParticleTable::GetParticleTable()};
    const auto processTable{G4ProcessTable::GetProcessTable()};
    const auto decayMakeSpin{new HadronDecayMakeSpin};
    for (auto&& hadron : fgMakeMuonSpinHadronList) {
        const auto particle{particleTable->FindParticle(G4String{hadron})};
        if (particle == nullptr) {
            MasterException<JustWarning>(
                "Mustard.HadronDecayMakeSpinPhysics.HadronNotDefined",
                fmt::format(
                    "Hadron '{}' is not defined in the particle table; leaving the existing Decay process.", hadron));
            continue;
        }
        if (particle->GetDecayTable() == nullptr) {
            MasterException<JustWarning>(
                "Mustard.HadronDecayMakeSpinPhysics.HadronHasNoDecayTable",
                fmt::format(
                    "Hadron '{}' has no decay table; leaving the existing Decay process.", hadron));
            continue;
        }
        const auto manager{particle->GetProcessManager()};
        if (manager == nullptr) {
            continue;
        }
        if (const auto decay{processTable->FindProcess("Decay", particle)}) {
            manager->RemoveProcess(decay);
        }
        manager->AddProcess(decayMakeSpin);
        manager->SetProcessOrdering(decayMakeSpin, idxPostStep);
        manager->SetProcessOrdering(decayMakeSpin, idxAtRest);
    }
}

auto HadronDecayMakeSpinPhysics::HadronCanMakeMuonSpin(const G4ParticleDefinition& particle) -> bool {
    const std::string_view name{particle.GetParticleName()};
    return std::find(fgMakeMuonSpinHadronList.begin(), fgMakeMuonSpinHadronList.end(), name) != fgMakeMuonSpinHadronList.end();
}

} // namespace Mustard::Geant4X::inline Physics
