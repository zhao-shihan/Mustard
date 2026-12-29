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

#include "G4ios.hh"

#include "mp1/mp1.hpp"

#include <string>

namespace Mustard::Geant4X::inline Management {

auto Exception(G4ExceptionSeverity severity,
               const std::string& code,
               const std::string& message,
               const std::source_location& loc) -> void {
    switch (severity) {
    case FatalException:
    case FatalErrorInArgument:
    case RunMustBeAborted:
    case EventMustBeAborted:
        PrintError(G4cerr, message, loc);
        break;
    case JustWarning:
        PrintWarning(G4cerr, message, loc);
        break;
    case IgnoreTheIssue:
        break;
    }
    G4Exception(loc.function_name(), code.c_str(), severity, message.c_str());
}

auto MasterException(G4ExceptionSeverity severity,
                     const std::string& code,
                     const std::string& message,
                     const std::source_location& loc) -> void {
    if (not mp1::available() or mp1::comm_world().rank() == 0) {
        Exception(severity, code, message, loc);
    }
}

} // namespace Mustard::Geant4X::inline Management
