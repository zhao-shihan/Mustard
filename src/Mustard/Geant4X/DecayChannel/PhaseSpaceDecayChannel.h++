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
/// the nominal parent mass.  A daughter has an active width when its width
/// exceeds `HadronDecayDataCommon::DynamicMassRelativeWidthThreshold()` times
/// its nominal mass.  If no
/// daughter has an active width, the daughter masses are fixed at their
/// nominal values and the channel is open exactly for parent masses at or
/// above the nominal daughter mass sum.  A zero decay range mass selects the
/// Geant4 zero-width limit and forces nominal daughter masses even when a
/// daughter has an active width.
///
/// For a no-width channel, a parent mass in the one-sided endpoint window
/// `[sumNominal, sumNominal + tolerance]` returns deterministic zero-momentum
/// endpoint products, where `tolerance` is
/// `muc::tolerance<double>::at(parentMass, sumNominal)` (absolute machine
/// epsilon plus a square-root-epsilon relative term).  The endpoint products
/// carry their nominal masses at rest, so their total four-momentum is
/// `(sumNominal, 0)` and the energy residual `parentMass - sumNominal` is at
/// most `tolerance`; the residual vanishes at `parentMass == sumNominal`.
/// The window is one-sided: a parent mass below `sumNominal` is closed even
/// when `sumNominal - parentMass` is within `tolerance`.
///
/// In the other open cases the channel samples daughter masses and momenta.
/// Failure paths are explicit: an unavailable parent returns a null pointer
/// from `DecayIt`; a closed channel, a daughter-count violation, a sampling
/// failure, or an unresolved daughter emits a Geant4 warning and returns an
/// empty product list; a non-finite or negative decay range mass raises a
/// fatal Geant4 exception; invalid construction arguments raise a fatal
/// Geant4 exception.  A non-aborting exception handler observes these fatal
/// notifications without terminating the process.
class PhaseSpaceDecayChannel : public G4VDecayChannel {
public:
    /// @brief Construct a phase-space decay channel from a daughter list.
    /// @param parentName Name of the parent particle.
    /// @param br Branching ratio.
    /// @param daughterNames Daughter names in decay-product order; the span size is the daughter count, in [2, MaxDaughters()].
    /// @param verbose Verbose level.
    /// @throws FatalException If the parent name or a daughter name is empty or the daughter count is outside [2, MaxDaughters()].
    PhaseSpaceDecayChannel(std::string_view parentName, double br,
                           std::span<const std::string_view> daughterNames, int verbose = 1);
    /// @brief Construct a phase-space decay channel from an initializer list of daughter names.
    /// @param parentName Name of the parent particle.
    /// @param br Branching ratio.
    /// @param daughterNames Daughter names in decay-product order; the list size is the daughter count, in [2, MaxDaughters()].
    /// @param verbose Verbose level.
    /// @throws FatalException If the parent name or a daughter name is empty or the daughter count is outside [2, MaxDaughters()].
    PhaseSpaceDecayChannel(std::string_view parentName, double br,
                           std::initializer_list<std::string_view> daughterNames, int verbose = 1);

    /// @brief Check whether the channel is open at the given parent mass.
    /// @param parentMass Parent mass; a negative value selects the nominal mass.
    /// @return Whether the sampler can produce a kinematically valid decay; for a no-width
    ///         channel this is equivalent to the parent mass being at or above the nominal
    ///         daughter mass sum, and the endpoint tolerance does not open the channel below it.
    /// @throws FatalException If the decay range mass is not finite or is negative.
    auto IsOKWithParentMass(double parentMass) -> bool override;
    /// @brief Generate the decay products in the parent rest frame.
    /// @param parentMass Parent mass; a negative value selects the nominal mass.
    /// @return Decay products; an empty product list when the decay is closed or sampling fails;
    ///         a null pointer when the parent particle is unavailable.
    /// @throws FatalException If the decay range mass is not finite or is negative.
    /// @note For a no-width channel, a parent mass in the one-sided endpoint window
    ///       `[sumNominal, sumNominal + tolerance]` returns deterministic zero-momentum
    ///       endpoint products with nominal daughter masses; the energy residual
    ///       `parentMass - sumNominal` is bounded by the endpoint tolerance.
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
    static constexpr int fgMaxSamplingAttempts{1'000'000};
};

} // namespace Mustard::Geant4X::inline DecayChannel
