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

#include "Mustard/Env/BasicEnv.h++"
#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Run/MPIRunManager.h++"
#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/Parallel/ReseedRandomEngine.h++"

#include "CLHEP/Random/Random.h"

#include "G4Run.hh"

#include "mp1/mp1.hpp"

#include "muc/utility"

#include "fmt/format.h"

#include <stdexcept>

namespace Mustard::Geant4X::inline Run {

namespace impl {

namespace {

auto FlipG4cout(std::optional<ScopedG4coutSilencer>& g4coutSilencer) -> void {
    if (mp1::comm_world().rank() == 0 and
        Env::VerboseLevelReach<'E'>()) {
        return;
    }
    if (g4coutSilencer) {
        g4coutSilencer.reset();
    } else {
        g4coutSilencer.emplace();
    }
}

} // namespace

PreG4RunManagerInitSinkG4cout::PreG4RunManagerInitSinkG4cout() :
    fG4coutSilencer{} {
    FlipG4cout(fG4coutSilencer);
}

PostG4RunManagerInitRestoreG4cout::PostG4RunManagerInitRestoreG4cout(PreG4RunManagerInitSinkG4cout* pre) {
    FlipG4cout(pre->fG4coutSilencer);
}

} // namespace impl

MPIRunManager::MPIRunManager() :
    impl::PreG4RunManagerInitSinkG4cout{},
    G4RunManager{},
    impl::PostG4RunManagerInitRestoreG4cout{this},
    fExecutor{"G4Run", "Simulation", "G4Event"},
    fMessengerRegister{this} {
    printModulo = -1;
    SetVerboseLevel(muc::to_underlying(Env::BasicEnv::Instance().VerboseLevel()));
}

auto MPIRunManager::PrintProgress(bool print) -> void {
    fExecutor.PrintProgress(print);
    printModulo = -1;
}

auto MPIRunManager::PrintProgressInterval(muc::chrono::seconds<double> t) -> void {
    fExecutor.PrintProgressInterval(t);
    printModulo = -1;
}

auto MPIRunManager::BeamOn(int nEvent, gsl::czstring macroFile, int nSelect) -> void {
    // Reseed the process-wide unified engine through its CLHEP handle; ROOT's
    // gRandom is a handle of that same engine, hence reseeded with it. A process
    // whose environment installed no unified engine only has its CLHEP engine
    // reseeded.
    if (auto randomEngine{CLHEP::HepRandom::getTheEngine()}) [[likely]] {
        Parallel::ReseedRandomEngine(*randomEngine);
    } else {
        Exception<FatalException>(
            "Mustard.MPIRunManager.NoGlobalRandomEngine",
            "CLHEP global random engine has been uninstalled, cannot reseed it.");
    }
    G4RunManager::BeamOn(nEvent, macroFile, nSelect);
}

auto MPIRunManager::DoEventLoop(int nEvent, gsl::czstring macroFile, int nSelect) -> void {
    InitializeEventLoop(nEvent, macroFile, nSelect);
    // Set name for message. If nEvent is 0, currentRun can be nullptr.
    if (currentRun) {
        fExecutor.ExecutionName(fmt::format("G4Run {}", currentRun->GetRunID()));
    }
    // Event loop
    fExecutor.Run(numberOfEventToBeProcessed, [this](auto eventID) {
        ProcessOneEvent(eventID);
        TerminateOneEvent();
        if (runAborted) {
            Throw<std::runtime_error>("G4Run aborted.");
        }
    });
    // If multi-threading, TerminateEventLoop() is invoked after all threads are finished.
    // MPIRunManager::runManagerType is sequentialRM.
    if (runManagerType == sequentialRM) {
        TerminateEventLoop();
    }
}

} // namespace Mustard::Geant4X::inline Run
