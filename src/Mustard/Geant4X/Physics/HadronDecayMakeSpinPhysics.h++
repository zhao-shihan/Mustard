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

#include "G4VPhysicsConstructor.hh"

#include <array>
#include <string_view>

class G4ParticleDefinition;

namespace Mustard::Geant4X::inline Physics {

/// @brief Physics constructor installing HadronDecayMakeSpin on hadrons whose
/// decays can make muon spin. It replaces the existing Decay process of the
/// charged pions, kaons and D, Ds, B and Bc mesons and leaves every other
/// particle untouched. Register it after HadronDecayPhysics.
class HadronDecayMakeSpinPhysics : public G4VPhysicsConstructor {
public:
    explicit HadronDecayMakeSpinPhysics(int verbose);

    /// @brief Nothing to do; the reference list creates the particle definitions.
    auto ConstructParticle() -> void override {}
    auto ConstructProcess() -> void override;

    /// @brief Returns the hadrons whose decays can make muon spin.
    static auto MakeMuonSpinHadron() -> const std::array<std::string_view, 12>& { return fgMakeMuonSpinHadronList; }
    /// @brief Returns whether @p particle is in MakeMuonSpinHadron().
    static auto HadronCanMakeMuonSpin(const G4ParticleDefinition& particle) -> bool;

private:
    static constexpr std::array<std::string_view, 12> fgMakeMuonSpinHadronList{
        "pi+", "pi-", "kaon+", "kaon-", "D+", "D-", "Ds+", "Ds-", "B+", "B-", "Bc+", "Bc-"};
};

} // namespace Mustard::Geant4X::inline Physics
