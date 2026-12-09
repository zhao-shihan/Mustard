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

#include "Mustard/Execution/Executor.h++"
#include "Mustard/Geant4X/Run/MPIRunMessenger.h++"
#include "Mustard/Geant4X/Utility/ScopedG4coutSilencer.h++"

#include "G4RunManager.hh"

#include "muc/chrono"

#include "gsl/gsl"

#include <optional>

namespace Mustard::Geant4X::inline Run {

namespace impl {

class PreG4RunManagerInitSinkG4cout {
    friend class PostG4RunManagerInitRestoreG4cout;

public:
    PreG4RunManagerInitSinkG4cout();

private:
    std::optional<ScopedG4coutSilencer> fG4coutSilencer;
};

class PostG4RunManagerInitRestoreG4cout {
public:
    PostG4RunManagerInitRestoreG4cout(PreG4RunManagerInitSinkG4cout* pre);
};

} // namespace impl

class MPIRunManager : private impl::PreG4RunManagerInitSinkG4cout,
                      public G4RunManager,
                      private impl::PostG4RunManagerInitRestoreG4cout {
public:
    MPIRunManager();

    static auto GetRunManager() -> auto { return static_cast<MPIRunManager*>(G4RunManager::GetRunManager()); }

    auto PrintProgress(bool print) -> void;
    auto PrintProgressInterval(muc::chrono::seconds<double> t) -> void;

    auto BeamOn(int nEvent, gsl::czstring macroFile = nullptr, int nSelect = -1) -> void override;
    auto DoEventLoop(int nEvent, gsl::czstring macroFile, int nSelect) -> void override;

    auto PrintRunSummary() const -> void { fExecutor.PrintExecutionSummary(); }

private:
    Executor<int> fExecutor;

    MPIRunMessenger::Register<MPIRunManager> fMessengerRegister;
};

} // namespace Mustard::Geant4X::inline Run
