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

#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/IO/PrettyLog.h++"

#include "G4ios.hh"

#include "mp1/mp1.hpp"

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

namespace Mustard::Geant4X::inline Management {

namespace impl {
namespace {
namespace ExceptionImpl {

auto FlushStreams() -> void {
    G4cerr.flush();
    G4debug.flush();
    G4cout.flush();
    std::cerr.flush();
    std::clog.flush();
    std::cout.flush();
    std::fflush(stderr);
    std::fflush(stdout);
}

[[noreturn]] auto Abort() -> void {
    FlushStreams();
    std::signal(SIGABRT, SIG_DFL);
    std::abort();
}

auto PrintMessage(G4ExceptionSeverity severity, const std::string& message, const std::source_location& loc) -> void {
    if (severity == JustWarning) {
        PrintWarning(G4cerr, message, loc);
    } else if (severity != IgnoreTheIssue) {
        PrintError(G4cerr, message, loc);
    }
}

auto OnMaster() -> bool {
    return not mp1::available() or mp1::comm_world().rank() == 0;
}

[[noreturn]] auto RaiseFatal(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
                             const std::source_location& loc) -> void {
    // Let G4 print its fatal report and abort without Mustard's stack-trace handler.
    FlushStreams();
    std::signal(SIGABRT, SIG_DFL);
    PrintMessage(severity, message, loc);
    G4Exception(loc.function_name(), code.c_str(), severity, message.c_str());
    Abort();
}

} // namespace ExceptionImpl
} // namespace
} // namespace impl

auto Exception(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
               const std::source_location& loc) -> void {
    if (severity == FatalException or severity == FatalErrorInArgument) {
        impl::ExceptionImpl::RaiseFatal(severity, code, message, loc);
    }
    impl::ExceptionImpl::PrintMessage(severity, message, loc);
    G4Exception(loc.function_name(), code.c_str(), severity, message.c_str());
}

template<G4ExceptionSeverity S>
    requires(S == FatalException or S == FatalErrorInArgument)
auto Exception(const std::string& code, const std::string& message,
               const std::source_location& loc) -> void {
    impl::ExceptionImpl::RaiseFatal(S, code, message, loc);
}

template auto Exception<FatalException>(const std::string&, const std::string&, const std::source_location&) -> void;
template auto Exception<FatalErrorInArgument>(const std::string&, const std::string&, const std::source_location&) -> void;

auto MasterException(G4ExceptionSeverity severity, const std::string& code, const std::string& message,
                     const std::source_location& loc) -> void {
    if (impl::ExceptionImpl::OnMaster()) {
        Exception(severity, code, message, loc);
    } else if (severity == FatalException or severity == FatalErrorInArgument) {
        impl::ExceptionImpl::Abort();
    }
}

template<G4ExceptionSeverity S>
    requires(S == FatalException or S == FatalErrorInArgument)
auto MasterException(const std::string& code, const std::string& message,
                     const std::source_location& loc) -> void {
    if (impl::ExceptionImpl::OnMaster()) {
        impl::ExceptionImpl::RaiseFatal(S, code, message, loc);
    }
    impl::ExceptionImpl::Abort();
}

template auto MasterException<FatalException>(const std::string&, const std::string&, const std::source_location&) -> void;
template auto MasterException<FatalErrorInArgument>(const std::string&, const std::string&, const std::source_location&) -> void;

} // namespace Mustard::Geant4X::inline Management
