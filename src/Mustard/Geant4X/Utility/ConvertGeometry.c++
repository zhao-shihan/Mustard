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
#include "Mustard/Geant4X/Utility/ConvertGeometry.h++"
#include "Mustard/Geant4X/Utility/ScopedG4coutSilencer.h++"
#include "Mustard/IO/CreateTemporaryFile.h++"
#include "Mustard/IO/File.h++"

#include "TMacro.h"

#include "G4GDMLParser.hh"
#include "G4LogicalVolume.hh"

#include "gsl/gsl"

#include "fmt/format.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace Mustard::Geant4X::inline Utility {

auto ConvertGeometryToGDMLText(const G4LogicalVolume* g4Geom) -> std::string {
    const auto tempGDMLPath{CreateTemporaryFile("g4geom", ".gdml")};
    const auto _{gsl::finally([&] {
        std::error_code muteRemoveError;
        std::filesystem::remove(tempGDMLPath, muteRemoveError);
    })};
    {
        G4GDMLParser gdml;
        gdml.SetAddPointerToName(true);
        gdml.SetOutputFileOverwrite(true);
        ScopedG4coutSilencer silencer;
        gdml.Write(tempGDMLPath.generic_string(), g4Geom);
    }
    std::ostringstream tempText;
    tempText << File<std::ifstream>{std::move(tempGDMLPath)}->rdbuf();
    return tempText.str();
}

auto ConvertGeometryToTMacro(const std::string& name, const std::filesystem::path& output, const G4LogicalVolume* g4Geom) -> std::unique_ptr<TMacro> {
    const auto tempMacroPath{CreateTemporaryFile(name, ".C")};
    const auto _{gsl::finally([&] {
        std::error_code muteRemoveError;
        std::filesystem::remove(tempMacroPath, muteRemoveError);
    })};
    fmt::println(File<std::FILE>{tempMacroPath, "w"}, R"macro(
#include <fstream>
#include <iostream>

auto {0}() -> void {{
    std::ofstream gdmlFile{{"{1}"}};
    if (gdmlFile.fail()) {{
        std::cerr << "\nerror opening {1}" << std::endl;
        return;
    }}
    gdmlFile << R"{0}({2}){0}""\n";
    std::cout << "\nGDML has been saved to {1}" << std::endl;
}}
)macro",
                 name, output.generic_string(), ConvertGeometryToGDMLText(g4Geom));
    auto macro{std::make_unique<TMacro>(name.c_str(), "Generate GDML file")};
    const auto lines{macro->ReadFile(tempMacroPath.generic_string().c_str())};
    if (lines == 0) {
        Exception<FatalErrorInArgument>(
            "Mustard.ConvertGeometry.TempMacroUnreadable",
            "Error opening temp macro file.");
    }
    return macro;
}

} // namespace Mustard::Geant4X::inline Utility
