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

#pragma once

#include "G4Exception.hh"

#include <source_location>
#include <string>

namespace Mustard::Geant4X::inline Management {

/// @brief Issue a G4Exception with Mustard-level logging.
/// @details Fatal severities terminate the process by `SIGABRT`.
/// @param severity The G4Exception severity.
/// @param code The exception code.
/// @param message The exception message.
/// @param loc The call site.
auto Exception(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
               const std::source_location& loc = std::source_location::current()) -> void;

/// @brief Issue a non-fatal G4Exception with Mustard-level logging.
/// @tparam S The G4Exception severity.
/// @param code The exception code.
/// @param message The exception message.
/// @param loc The call site.
template<G4ExceptionSeverity S>
    requires(S != FatalException and S != FatalErrorInArgument)
auto Exception(const std::string& code, const std::string& message,
               const std::source_location& loc = std::source_location::current()) -> void { Exception(S, code, message, loc); }

/// @brief Issue a fatal G4Exception with Mustard-level logging, terminating the process by `SIGABRT`.
/// @tparam S The G4Exception severity.
/// @param code The exception code.
/// @param message The exception message.
/// @param loc The call site.
template<G4ExceptionSeverity S>
    requires(S == FatalException or S == FatalErrorInArgument)
[[noreturn]] auto Exception(const std::string& code, const std::string& message,
                            const std::source_location& loc = std::source_location::current()) -> void;

/// @brief Issue a G4Exception with Mustard-level logging, only from the master process.
/// @details Fatal severities must be called on every rank; every calling process terminates by `SIGABRT`.
/// @param severity The G4Exception severity.
/// @param code The exception code.
/// @param message The exception message.
/// @param loc The call site.
auto MasterException(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
                     const std::source_location& loc = std::source_location::current()) -> void;

/// @brief Issue a non-fatal G4Exception with Mustard-level logging, only from the master process.
/// @tparam S The G4Exception severity.
/// @param code The exception code.
/// @param message The exception message.
/// @param loc The call site.
template<G4ExceptionSeverity S>
    requires(S != FatalException and S != FatalErrorInArgument)
auto MasterException(const std::string& code, const std::string& message,
                     const std::source_location& loc = std::source_location::current()) -> void { MasterException(S, code, message, loc); }

/// @brief Issue a fatal G4Exception with Mustard-level logging from the master process.
/// @details Every rank must call this overload; every calling process terminates by `SIGABRT`.
/// @tparam S The G4Exception severity.
/// @param code The exception code.
/// @param message The exception message.
/// @param loc The call site.
template<G4ExceptionSeverity S>
    requires(S == FatalException or S == FatalErrorInArgument)
[[noreturn]] auto MasterException(const std::string& code, const std::string& message,
                                  const std::source_location& loc = std::source_location::current()) -> void;

} // namespace Mustard::Geant4X::inline Management
