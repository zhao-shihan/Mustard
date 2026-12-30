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
#include "Mustard/Geant4X/Physics/DecayPhysicsWithDominantChannelBase.h++"
#include "Mustard/IO/PrettyLog.h++"

#include "G4DecayTable.hh"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Mustard::Geant4X::inline Physics {

auto DecayPhysicsWithDominantChannelBase::UpdateDecayBRFor(const G4ParticleDefinition* particle) -> void {
    const auto decay{particle->GetDecayTable()};
    // set rare decay mode first
    AssignMinorDecayBR(decay);
    // then set main decay mode
    double mainDecayBR{1};
    for (auto i{1}; i < decay->entries(); ++i) {
        mainDecayBR -= decay->GetDecayChannel(i)->GetBR();
    }
    if (mainDecayBR < -std::numeric_limits<double>::epsilon()) [[unlikely]] {
        decay->DumpInfo();
        Exception<JustWarning>(
            "Mustard.DecayPhysicsWithDominantChannelBase.BranchingRatioSumExceedsOne",
            "Impossible to normalize decay branching ratio (sum of minor channel BR > 1), resetting all BRs.");
        ResetDecayBR();
        return;
    }
    decay->GetDecayChannel(0)->SetBR(std::max(0., mainDecayBR));
}

auto DecayPhysicsWithDominantChannelBase::ResetDecayBRFor(const G4ParticleDefinition* particle) -> void {
    const auto decay{particle->GetDecayTable()};
    // reset rare decay mode first
    ResetMinorDecayBR();
    AssignMinorDecayBR(decay);
    // then reset main decay mode
    double mainDecayBR{1};
    for (auto i{1}; i < decay->entries(); ++i) {
        mainDecayBR -= decay->GetDecayChannel(i)->GetBR();
    }
    if (mainDecayBR < -std::numeric_limits<double>::epsilon()) [[unlikely]] {
        decay->DumpInfo();
        Exception<FatalException>(
            "Mustard.DecayPhysicsWithDominantChannelBase.BranchingRatioSumExceedsOne",
            "Impossible to normalize decay branching ratio (sum of minor channel BR > 1).");
    }
    decay->GetDecayChannel(0)->SetBR(std::max(0., mainDecayBR));
}

} // namespace Mustard::Geant4X::inline Physics
