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

#include "Mustard/Geant4X/Physics/HadronDecayMessenger.h++"
#include "Mustard/Geant4X/Physics/HadronDecayPhysics.h++"

#include "G4ApplicationState.hh"
#include "G4String.hh"
#include "G4UIcmdWithABool.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIcommand.hh"
#include "G4UIdirectory.hh"

namespace Mustard::Geant4X::inline Physics {

HadronDecayMessenger::HadronDecayMessenger() :
    SingletonMessenger{},
    fDirectory{},
    fEnable{},
    fStatus{},
    fDump{},
    fVersion{} {
    fDirectory = std::make_unique<G4UIdirectory>("/Mustard/Physics/HadronDecay/");
    fDirectory->SetGuidance("Unified generated and fixed G4-default hadron decay tables.");

    fEnable = std::make_unique<G4UIcmdWithABool>("/Mustard/Physics/HadronDecay/Enable", this);
    fEnable->SetGuidance("Enable (true, default) or disable (false) the generated hadron and fixed G4-default decay tables. "
                         "Disable restores the captured original Geant4 tables; enable reinstalls the retained validated tables. "
                         "The tables are built at ConstructParticle even when disabled; use the command before /run/initialize "
                         "to keep the Geant4 defaults for the run.");
    fEnable->SetParameterName("enabled", true);
    fEnable->SetDefaultValue(true);
    fEnable->AvailableForStates(G4State_PreInit, G4State_Idle);

    fStatus = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/HadronDecay/Status", this);
    fStatus->SetGuidance("Print enable/install state, generated/fixed/untouched table counts, provenance and post-install check.");
    fStatus->AvailableForStates(G4State_PreInit, G4State_Idle);

    fDump = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/HadronDecay/Dump", this);
    fDump->SetGuidance("Print the effective channels of the generated and fixed G4-default tables.");
    fDump->AvailableForStates(G4State_PreInit, G4State_Idle);

    fVersion = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/HadronDecay/Version", this);
    fVersion->SetGuidance("Print the PDG edition, Geant4 version and data SHA-256 values.");
    fVersion->AvailableForStates(G4State_PreInit, G4State_Idle);
}

HadronDecayMessenger::~HadronDecayMessenger() = default;

auto HadronDecayMessenger::SetNewValue(G4UIcommand* command, G4String value) -> void {
    if (command == fEnable.get()) {
        const auto enabled{fEnable->GetNewBoolValue(value)};
        Deliver<HadronDecayPhysics>([&](auto&& receiver) { receiver.Enable(enabled); });
    } else if (command == fStatus.get()) {
        Deliver<HadronDecayPhysics>([](auto&& receiver) { receiver.Status(); });
    } else if (command == fDump.get()) {
        Deliver<HadronDecayPhysics>([](auto&& receiver) { receiver.Dump(); });
    } else if (command == fVersion.get()) {
        Deliver<HadronDecayPhysics>([](auto&& receiver) { receiver.Version(); });
    }
}

} // namespace Mustard::Geant4X::inline Physics
