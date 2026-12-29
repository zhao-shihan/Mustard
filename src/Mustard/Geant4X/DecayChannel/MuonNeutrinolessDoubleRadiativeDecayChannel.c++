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

#include "Mustard/Geant4X/DecayChannel/MuonNeutrinolessDoubleRadiativeDecayChannel.h++"
#include "Mustard/Geant4X/Management/Exception.h++"

#include "fmt/format.h"

#include <string_view>

namespace Mustard::Geant4X::inline DecayChannel {

MuonNeutrinolessDoubleRadiativeDecayChannel::MuonNeutrinolessDoubleRadiativeDecayChannel(std::string_view parentName, double br, int verbose) :
    PhaseSpaceDecayChannel(parentName, br, {DaughterLeptonName(parentName), "gamma", "gamma"}, verbose) {}

auto MuonNeutrinolessDoubleRadiativeDecayChannel::DaughterLeptonName(std::string_view parentName) -> std::string_view {
    if (parentName == "mu-") {
        return "e-";
    } else if (parentName == "mu+") {
        return "e+";
    } else {
        Exception<FatalException>(
            "Mustard.MuonNeutrinolessDoubleRadiativeDecayChannel.InvalidParentParticle",
            fmt::format("Parent particle is not mu- or mu+ but {}.", parentName));
        return {};
    }
}

} // namespace Mustard::Geant4X::inline DecayChannel
