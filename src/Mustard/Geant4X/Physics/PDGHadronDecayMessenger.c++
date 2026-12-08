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

#include "Mustard/Geant4X/Physics/PDGHadronDecayMessenger.h++"
#include "Mustard/Geant4X/Physics/PDGHadronDecayPhysics.h++"

#include "G4UIcmdWithABool.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIdirectory.hh"

namespace Mustard::Geant4X::inline Physics {

PDGHadronDecayMessenger::PDGHadronDecayMessenger() :
    SingletonMessenger{},
    fDirectory{},
    fLightEnable{},
    fLightStatus{},
    fLightDump{},
    fHeavyEnable{},
    fHeavyStatus{},
    fHeavyDump{} {
    // The Geant4 UI command classes take the command path and the guidance text
    // as `const char*`; the string literals below are converted at that Geant4
    // interface and copied by Geant4 at construction time.
    fDirectory = std::make_unique<G4UIdirectory>("/Mustard/Physics/PDGHadronDecay/");
    fDirectory->SetGuidance("PDG hadron decay (meson/baryon) tables.");

    fLightEnable = std::make_unique<G4UIcmdWithABool>("/Mustard/Physics/PDGHadronDecay/LightEnable", this);
    fLightEnable->SetGuidance("Enable (true, default) or disable (false) the PDG light hadron decay tables. "
                              "The command is available in PreInit and Idle and applies to the tables immediately: "
                              "disable restores the Geant4 default tables, enable reinstalls the PDG tables. "
                              "Use it before /run/initialize in a batch macro to run with the Geant4 defaults.");
    fLightEnable->SetParameterName("enabled", false);
    fLightEnable->AvailableForStates(G4State_PreInit, G4State_Idle);

    fLightStatus = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/PDGHadronDecay/LightStatus", this);
    fLightStatus->SetGuidance("Print the light enable/install state, replaced-state and channel counts "
                              "and the kept Geant4 default states.");
    fLightStatus->AvailableForStates(G4State_PreInit, G4State_Idle);

    fLightDump = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/PDGHadronDecay/LightDump", this);
    fLightDump->SetGuidance("Print the effective light decay channels of the replaced and of the kept Geant4 default states.");
    fLightDump->AvailableForStates(G4State_PreInit, G4State_Idle);

    fHeavyEnable = std::make_unique<G4UIcmdWithABool>("/Mustard/Physics/PDGHadronDecay/HeavyEnable", this);
    fHeavyEnable->SetGuidance("Enable (true, default) or disable (false) the PDG heavy-flavour decay tables. "
                              "The command is available in PreInit and Idle and applies to the tables immediately: "
                              "disable restores the Geant4 default tables, enable reinstalls the PDG tables. "
                              "Use it before /run/initialize in a batch macro to run with the Geant4 defaults.");
    fHeavyEnable->SetParameterName("enabled", false);
    fHeavyEnable->AvailableForStates(G4State_PreInit, G4State_Idle);

    fHeavyStatus = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/PDGHadronDecay/HeavyStatus", this);
    fHeavyStatus->SetGuidance("Print the heavy-flavour enable/install state, replaced-state and channel counts "
                              "and the kept Geant4 dummy states.");
    fHeavyStatus->AvailableForStates(G4State_PreInit, G4State_Idle);

    fHeavyDump = std::make_unique<G4UIcmdWithoutParameter>("/Mustard/Physics/PDGHadronDecay/HeavyDump", this);
    fHeavyDump->SetGuidance("Print the effective heavy-flavour decay channels, including the model flags.");
    fHeavyDump->AvailableForStates(G4State_PreInit, G4State_Idle);
}

PDGHadronDecayMessenger::~PDGHadronDecayMessenger() = default;

auto PDGHadronDecayMessenger::SetNewValue(G4UIcommand* command, G4String value) -> void {
    if (command == fLightEnable.get()) {
        const auto enabled{fLightEnable->GetNewBoolValue(value)};
        Deliver<PDGHadronDecayPhysics>([&](auto&& receiver) { receiver.LightEnable(enabled); });
    } else if (command == fLightStatus.get()) {
        Deliver<PDGHadronDecayPhysics>([](auto&& receiver) { receiver.LightStatus(); });
    } else if (command == fLightDump.get()) {
        Deliver<PDGHadronDecayPhysics>([](auto&& receiver) { receiver.LightDump(); });
    } else if (command == fHeavyEnable.get()) {
        const auto enabled{fHeavyEnable->GetNewBoolValue(value)};
        Deliver<PDGHadronDecayPhysics>([&](auto&& receiver) { receiver.HeavyEnable(enabled); });
    } else if (command == fHeavyStatus.get()) {
        Deliver<PDGHadronDecayPhysics>([](auto&& receiver) { receiver.HeavyStatus(); });
    } else if (command == fHeavyDump.get()) {
        Deliver<PDGHadronDecayPhysics>([](auto&& receiver) { receiver.HeavyDump(); });
    }
}

} // namespace Mustard::Geant4X::inline Physics
