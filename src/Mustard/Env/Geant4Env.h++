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

#include "Mustard/CLI/CLI.h++"
#include "Mustard/CLI/Module/Geant4Module.h++"
#include "Mustard/Env/MPIMonteCarloEnv.h++"
#include "Mustard/Env/ObjectRegistry/PassiveSingleton.h++"

#include "muc/random"

#include <concepts>
#include <optional>

namespace Mustard::Env {

/// @brief Geant4-specialized MPI Monte Carlo environment.
/// @details Inherits the full MPI distribution and Monte Carlo random engine
/// capabilities via `MPIMonteCarloEnv`. The installed engine is a Xoshiro512++
/// engine unless the caller passes another one, and the --rng option can
/// select another one. Integrates Geant4 CLI module support for Geant4
/// simulation workflows. Uses the passive singleton pattern — clients access
/// the environment via `Geant4Env::Instance()`.
class Geant4Env : virtual public MPIMonteCarloEnv,
                  public PassiveSingleton<Geant4Env> {
protected:
    /// @brief Constructs the Geant4 environment without printing the start banner.
    /// @param argc  Argument count passed to `main`.
    /// @param argv  Argument vector passed to `main`.
    /// @param cli   CLI object for Geant4 and general argument processing.
    /// @param verboseLevel  Logging verbosity threshold.
    /// @param showBannerHint  Whether banner hint should be tracked despite suppression.
    /// @param engine  Random engine to install; a Xoshiro512++ engine if empty,
    /// and overridden when --rng is given.
    Geant4Env(NoBanner, int argc, char* argv[], CLI::CLI<>& cli,
              enum VerboseLevel verboseLevel,
              bool showBannerHint,
              std::optional<muc::any_rng> engine);

public:
    /// @brief Constructs the Geant4 environment and optionally prints banners.
    /// @param argc  Argument count passed to `main`.
    /// @param argv  Argument vector passed to `main`.
    /// @param cli   CLI object for Geant4 and general argument processing.
    /// @param engine  Random engine to install; a Xoshiro512++ engine if empty,
    /// and overridden when --rng is given.
    /// @param verboseLevel  Logging verbosity threshold.
    /// @param showBannerHint  Whether start/exit banner behavior is enabled.
    Geant4Env(int argc, char* argv[], CLI::CLI<>& cli,
              std::optional<muc::any_rng> engine = {},
              enum VerboseLevel verboseLevel = {},
              bool showBannerHint = true);

    using PassiveSingleton<Geant4Env>::Instance;
    using PassiveSingleton<Geant4Env>::Available;
    using PassiveSingleton<Geant4Env>::Expired;
    using PassiveSingleton<Geant4Env>::Instantiated;
};

} // namespace Mustard::Env
