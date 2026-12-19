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

#include "G4VDecayChannel.hh"

#include <initializer_list>
#include <span>
#include <string_view>

class G4DecayProducts;

namespace Mustard::Geant4X::inline DecayChannel {

/// @brief N-body phase-space decay channel with a Mustard phase-space sampler.
///
/// The channel accepts 2 to 12 daughters.  Daughter masses are sampled from
/// independently truncated non-relativistic Breit-Wigner distributions with
/// the same shared kinematic window used by Geant4 phase-space decays, for all
/// multiplicities.  The sampled masses and PDG IDs are passed to
/// `Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, N>`.
///
/// `IsOKWithParentMass` uses the same kinematic window as the sampler.  A
/// non-negative parent mass is used literally, while a negative value selects
/// the nominal parent mass.  If the parent mass equals the sum of the nominal
/// daughter masses and no width acts, the channel returns zero-momentum
/// products.  Closed channels and sampling failures emit a warning and return
/// an empty product list.  Invalid construction arguments raise a fatal
/// Geant4 exception.
class PhaseSpaceDecayChannel : public G4VDecayChannel {
public:
    /// @brief Construct a phase-space decay channel from a daughter list.
    /// @param parentName Name of the parent particle.
    /// @param br Branching ratio.
    /// @param daughterNames Daughter names in decay-product order; the span size is the daughter count, in [2, MaxDaughters()].
    /// @param verbose Verbose level.
    /// @throws FatalException If the daughter count is outside [2, MaxDaughters()] or a name is empty.
    PhaseSpaceDecayChannel(std::string_view parentName, double br,
                           std::span<const std::string_view> daughterNames, int verbose = 1);
    /// @brief Construct a phase-space decay channel from an initializer list of daughter names.
    /// @param parentName Name of the parent particle.
    /// @param br Branching ratio.
    /// @param daughterNames Daughter names in decay-product order; the list size is the daughter count, in [2, MaxDaughters()].
    /// @param verbose Verbose level.
    /// @throws FatalException If the daughter count is outside [2, MaxDaughters()] or a name is empty.
    PhaseSpaceDecayChannel(std::string_view parentName, double br,
                           std::initializer_list<std::string_view> daughterNames, int verbose = 1);

    /// @brief Check whether the channel is open at the given parent mass.
    /// @param parentMass Parent mass; a negative value selects the nominal mass.
    /// @return Whether the sampler can produce a kinematically valid decay.
    auto IsOKWithParentMass(double parentMass) -> bool override;
    /// @brief Generate the decay products in the parent rest frame.
    /// @param parentMass Parent mass; a negative value selects the nominal mass.
    /// @return Decay products, or an empty product list when the decay is closed or sampling fails.
    /// @note Geant4 clamps a daughter's dynamical mass to zero when its 4-momentum gives
    ///       a mass below 1e-5 MeV; the near-zero tail of a broad daughter such as
    ///       f0(500) is intentionally left unguarded here.
    auto DecayIt(double parentMass = -1.0) -> G4DecayProducts* override;

    /// @brief Get the maximum number of daughters.
    /// @return Maximum number of daughters.
    static constexpr auto MaxDaughters() -> auto { return fgMaxDaughters; }

private:
    /// @brief Kinematic window and open status for one parent mass.
    struct SamplingSpec;
    /// @brief Compute the kinematic window for one parent mass.
    /// @param parentMass Parent mass; a negative value selects the nominal mass.
    /// @return Kinematic window and open status.
    auto ComputeSamplingSpec(double parentMass) -> SamplingSpec;
    /// @brief Sample daughter masses from the kinematic window.
    /// @param spec Kinematic window.
    /// @param masses Sampled daughter masses.
    /// @return Whether a kinematically open mass set was found.
    auto SampleDaughterMasses(const SamplingSpec& spec, std::span<double> masses) const -> bool;

private:
    static constexpr int fgMinDaughters{2};
    static constexpr int fgMaxDaughters{12};
    static constexpr double fgWithWidthRelativeThreshold{1.0e-3};
    static constexpr int fgMaxSamplingAttempts{1'000'000};
};

} // namespace Mustard::Geant4X::inline DecayChannel
