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

#include "Mustard/Physics/Generator/AcceptanceRejectionGenerator.h++"
#include "Mustard/Physics/Generator/EventGenerator.h++"
#include "Mustard/Physics/Generator/GENBOD.h++"
#include "Mustard/Physics/Generator/RAMBO.h++"

#include "muc/random"

#include <array>
#include <cmath>
#include <utility>

namespace Mustard::inline Physics::inline Generator {

/// @brief N-body phase-space generator producing unit-weight events.
///
/// The weighted phase-space backend is selected automatically from the
/// final-state masses and the c.m. energy. Both backends sample the same
/// phase-space distribution, so the selection affects sampling efficiency
/// only.
/// - GENBOD is used for N = 2, where its event weight is constant and no
///   rejection is needed.
/// - For N >= 3, GENBOD is used when the excess energy fraction
///   @f[
///   \eta = \frac{E_{\mathrm{cm}} - \sum_i m_i}{E_{\mathrm{cm}}}
///   @f]
///   is strictly below a multiplicity-dependent threshold, and RAMBO is used
///   otherwise (at or above the threshold). The threshold is @f$ 0.01 @f$ for
///   N = 4 with exactly two massive daughters (@f$ m_i > 0 @f$) and two
///   massless daughters (@f$ m_i = 0 @f$) when the ratio of the largest to the
///   smallest massive mass satisfies
///   @f$ \max_{i:\,m_i>0} m_i / \min_{i:\,m_i>0} m_i > 10 @f$; otherwise it is
///   @f$ 4.5 N^{-1.8} @f$.
///
/// The threshold parameters are empirical values chosen from timing benchmarks
/// of GENBOD and RAMBO acceptance-rejection generation over representative
/// multiplicity and mass configurations.
///
/// Every returned event has weight 1.
///
/// @tparam M Number of initial-state particles (M >= 1).
/// @tparam N Number of final-state particles (N >= 2).
/// @note Only random-engine-based generation is supported because
///       acceptance-rejection sampling requires extra random numbers and
///       possibly multiple proposals.
template<int M, int N>
    requires(N >= 2)
class AcceptanceRejectionPhaseSpaceGenerator : public EventGenerator<M, N> {
private:
    /// @brief The base class.
    using Base = EventGenerator<M, N>;

public:
    /// @brief Initial-state 4-momentum (or container type when M>1).
    using typename Base::InitialStateMomenta;
    /// @brief Final-state 4-momentum container type.
    using typename Base::FinalStateMomenta;
    /// @brief Generated event type.
    using typename Base::Event;

public:
    /// @brief Construct phase-space generator.
    /// @param pdgID Final-state PDG IDs (index order preserved).
    /// @param mass Final-state masses (index order preserved).
    AcceptanceRejectionPhaseSpaceGenerator(const std::array<int, N>& pdgID, const std::array<double, N>& mass);

    /// @brief Get final-state PDG IDs.
    /// @return Final-state PDG IDs.
    auto PDGID() const -> const auto& { return fGENBOD.PDGID(); }
    /// @brief Get final-state PDG ID.
    /// @param i Particle index.
    /// @return Particle PDG ID.
    auto PDGID(int i) const -> auto { return fGENBOD.PDGID(i); }
    /// @brief Get final-state masses.
    /// @return Final-state masses.
    auto Mass() const -> const auto& { return fGENBOD.Mass(); }
    /// @brief Get final-state mass.
    /// @param i Particle index.
    /// @return Particle mass.
    auto Mass(int i) const -> auto { return fGENBOD.Mass(i); }
    /// @brief Get the sum of final-state rest masses.
    /// @return Sum of final-state rest masses.
    auto SumMass() const -> double { return fGENBOD.SumMass(); }
    /// @brief Set final-state PDG IDs.
    /// @param pdgID Final-state PDG IDs (index order preserved).
    auto PDGID(const std::array<int, N>& pdgID) -> void;
    /// @brief Set final-state PDG ID.
    /// @param i Particle index.
    /// @param pdgID Particle PDG ID.
    auto PDGID(int i, int pdgID) -> void;
    /// @brief Set final-state masses.
    /// @param mass Final-state masses (index order preserved).
    auto Mass(const std::array<double, N>& mass) -> void;
    /// @brief Set final-state mass.
    /// @param i Particle index.
    /// @param mass Particle mass.
    auto Mass(int i, double mass) -> void;

    /// @brief Generate a unit-weight event.
    /// @param rng Reference to a random number engine.
    /// @param pI Initial-state 4-momenta.
    /// @return Accepted event with weight 1.
    auto operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event override;
    // Avoid hiding other operator() overloads from base class
    using Base::operator();

private:
    /// @brief Get the excess energy fraction threshold for the current configuration.
    /// @return Threshold on the excess energy fraction.
    auto ExcessEnergyFractionThreshold() const -> double;

private:
    GENBOD<M, N> fGENBOD; ///< GENBOD backend.
    RAMBO<M, N> fRAMBO;   ///< RAMBO backend.
};

} // namespace Mustard::inline Physics::inline Generator

#include "Mustard/Physics/Generator/AcceptanceRejectionPhaseSpaceGenerator.inl"
