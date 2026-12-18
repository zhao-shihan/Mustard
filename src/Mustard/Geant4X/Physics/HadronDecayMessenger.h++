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

#include "Mustard/Geant4X/Interface/SingletonMessenger.h++"

#include <memory>

class G4UIcmdWithABool;
class G4UIcmdWithoutParameter;
class G4UIdirectory;

namespace Mustard::Geant4X::inline Physics {

class HadronDecayPhysics;

/// @brief UI messenger for the unified hadron decay tables.
///
/// Commands: `/Mustard/Physics/HadronDecay/{Enable,Status,Dump,Version}`.
class HadronDecayMessenger final : public SingletonMessenger<HadronDecayMessenger,
                                                             HadronDecayPhysics> {
    friend Mustard::Env::SingletonFactory;

private:
    HadronDecayMessenger();
    ~HadronDecayMessenger();

public:
    auto SetNewValue(G4UIcommand* command, G4String value) -> void override;

private:
    std::unique_ptr<G4UIdirectory> fDirectory;
    std::unique_ptr<G4UIcmdWithABool> fEnable;
    std::unique_ptr<G4UIcmdWithoutParameter> fStatus;
    std::unique_ptr<G4UIcmdWithoutParameter> fDump;
    std::unique_ptr<G4UIcmdWithoutParameter> fVersion;
};

} // namespace Mustard::Geant4X::inline Physics
