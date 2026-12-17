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

#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/Physics/Generator/AcceptanceRejectionGenerator.h++"
#include "Mustard/Physics/Generator/EventGenerator.h++"
#include "Mustard/Physics/Generator/GENBOD.h++"
#include "Mustard/Physics/Generator/RAMBO.h++"

#include "muc/random"

#include "fmt/format.h"

#include <array>
#include <cmath>

namespace Mustard::inline Physics::inline Generator {

/// @brief N-body phase-space generator producing unit-weight events.
///
/// The weighted phase-space backend is selected automatically:
/// - GENBOD is used for N = 2.
/// - RAMBO is used for N >= 5.
/// - For N = 3 or 4, GENBOD is used when the kinetic energy fraction
///   @f[
///   \eta = \frac{E_{\mathrm{cm}} - \sum_i m_i}{E_{\mathrm{cm}}}
///   @f]
///   is below the configured threshold, and RAMBO is used otherwise.
///
/// The default threshold is 0.2. Every returned event has weight 1.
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

    /// @brief Get the near-threshold kinetic fraction threshold.
    /// @return Threshold on the kinetic energy fraction for N = 3 or 4.
    auto NearThresholdKineticFractionThreshold() const -> double { return fNearThresholdKineticFractionThreshold; }
    /// @brief Set the near-threshold kinetic fraction threshold.
    /// @param threshold Threshold on the kinetic energy fraction, in [0, 1].
    /// @note This setting only affects N = 3 or 4.
    auto NearThresholdKineticFractionThreshold(double threshold) -> void;

    /// @brief Generate a unit-weight event.
    /// @param rng Reference to a random number engine.
    /// @param pI Initial-state 4-momenta.
    /// @return Accepted event with weight 1.
    auto operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event override;
    // Avoid hiding other operator() overloads from base class
    using Base::operator();

private:
    GENBOD<M, N> fGENBOD;                          ///< GENBOD backend.
    RAMBO<M, N> fRAMBO;                            ///< RAMBO backend.
    double fNearThresholdKineticFractionThreshold; ///< Threshold on kinetic energy fraction.
};

} // namespace Mustard::inline Physics::inline Generator

#include "Mustard/Physics/Generator/AcceptanceRejectionPhaseSpaceGenerator.inl"
