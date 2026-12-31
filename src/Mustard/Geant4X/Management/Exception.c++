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

#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/IO/PrettyLog.h++"

#include "G4StateManager.hh"
#include "G4VExceptionHandler.hh"
#include "G4ios.hh"

#include "mp1/mp1.hpp"

#include "muc/utility"

#include "gsl/gsl"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>

namespace Mustard::Geant4X::inline Management {

namespace impl {
namespace {

class FatalExceptionHandler : public G4VExceptionHandler {
public:
    explicit FatalExceptionHandler(G4VExceptionHandler* previous) :
        fPrevious{previous} {}

    [[noreturn]] ~FatalExceptionHandler() override {
        G4cerr.flush();
        G4debug.flush();
        G4cout.flush();
        std::cerr.flush();
        std::clog.flush();
        std::cout.flush();
        std::fflush(stderr);
        std::fflush(stdout);
        std::_Exit(EXIT_FAILURE);
    }

    auto Notify(gsl::czstring originOfException, gsl::czstring exceptionCode, G4ExceptionSeverity severity, gsl::czstring description) -> bool override {
        if (fPrevious != nullptr) {
            fPrevious->Notify(originOfException, exceptionCode, severity, description);
        }
        return false;
    }

private:
    G4VExceptionHandler* fPrevious;
};

auto Exception(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
               const std::source_location& loc, bool issue) -> void {
    std::optional<impl::FatalExceptionHandler> handler;
    switch (severity) {
    case FatalException:
    case FatalErrorInArgument:
        handler.emplace(G4StateManager::GetStateManager()->GetExceptionHandler());
        [[fallthrough]];
    case RunMustBeAborted:
    case EventMustBeAborted:
        if (issue) {
            PrintError(G4cerr, message, loc);
        }
        break;
    case JustWarning:
        if (issue) {
            PrintWarning(G4cerr, message, loc);
        }
        break;
    case IgnoreTheIssue:
        break;
    }
    if (issue) {
        G4Exception(loc.function_name(), code.c_str(), severity, message.c_str());
    }
}

} // namespace
} // namespace impl

auto Exception(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
               const std::source_location& loc) -> void {
    impl::Exception(severity, code, message, loc, true);
}

template<G4ExceptionSeverity S>
    requires(S == FatalException or S == FatalErrorInArgument)
auto Exception(const std::string& code, const std::string& message,
               const std::source_location& loc) -> void {
    Exception(S, code, message, loc);
    muc::unreachable();
}

template auto Exception<FatalException>(const std::string&, const std::string&, const std::source_location&) -> void;
template auto Exception<FatalErrorInArgument>(const std::string&, const std::string&, const std::source_location&) -> void;

auto MasterException(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
                     const std::source_location& loc) -> void {
    impl::Exception(severity, code, message, loc, not mp1::available() or mp1::comm_world().rank() == 0);
}

template<G4ExceptionSeverity S>
    requires(S == FatalException or S == FatalErrorInArgument)
auto MasterException(const std::string& code, const std::string& message,
                     const std::source_location& loc) -> void {
    MasterException(S, code, message, loc);
    muc::unreachable();
}

template auto MasterException<FatalException>(const std::string&, const std::string&, const std::source_location&) -> void;
template auto MasterException<FatalErrorInArgument>(const std::string&, const std::string&, const std::source_location&) -> void;

} // namespace Mustard::Geant4X::inline Management
