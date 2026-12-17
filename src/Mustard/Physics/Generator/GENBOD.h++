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
#include "Mustard/Math/Vector.h++"
#include "Mustard/Physics/Generator/VersatileEventGenerator.h++"
#include "Mustard/Utility/FunctionAttribute.h++"
#include "Mustard/Utility/MathConstant.h++"

#include "CLHEP/Units/SystemOfUnits.h"

#include "muc/math"
#include "muc/numeric"

#include "fmt/format.h"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <functional>
#include <limits>
#include <utility>

namespace Mustard::inline Physics::inline Generator {

/// @brief N-body phase space generator using GENBOD algorithm
///
/// Implements the GENBOD function (W515 from CERNLIB) for generating
/// N-particle phase space events.
/// Based on:
///   F. James, Monte Carlo Phase Space, CERN 68-15 (1968)
///
/// Algorithm steps:
///  1. Generate sorted uniform variates for invariant masses
///  2. Calculate relative momenta in sequential rest frames
///  3. Construct initial two-particle system
///  4. Iteratively add particles with random rotations and apply
///     correct boosts
///
/// Complexity: O(N^2), but typically (e.g. N < 10) faster than RAMBO when
/// final states are massive.
///
/// Event weights from this generator is exact Jacobian from phase space
/// to [0,1]^(3N-4). The phase-space "2pi" convention follows PDG.
///
/// However, unlike RAMBO, event weights from GENBOD can vary largly
/// although final states are massless. RAMBO is recommended for
/// generating unweighted massless final states.
///
/// @tparam N Number of final-state particles (N >= 2)
template<int M, int N>
    requires(N >= 2)
class GENBOD : public VersatileEventGenerator<M, N, 3 * N - 4> {
public:
    /// @brief Initial-state 4-momentum
    using typename VersatileEventGenerator<M, N, 3 * N - 4>::InitialStateMomenta;
    /// @brief Final-state 4-momentum container type
    using typename VersatileEventGenerator<M, N, 3 * N - 4>::FinalStateMomenta;
    /// @brief Generated event type
    using typename VersatileEventGenerator<M, N, 3 * N - 4>::Event;
    /// @brief Random state container type
    using typename VersatileEventGenerator<M, N, 3 * N - 4>::RandomState;

public:
    /// @brief Construct GENBOD phase space generator
    /// @param pdgID Array of final-state particle PDG IDs (index order preserved)
    /// @param mass Array of final-state particle masses (index order preserved)
    GENBOD(const std::array<int, N>& pdgID, const std::array<double, N>& mass);

    /// @brief Generate event in c.m. frame using precomputed random numbers
    /// @param u Flat random numbers in 0--1
    /// @param pI Initial-state 4-momenta
    /// @return Generated event
    virtual auto operator()(const RandomState& u, InitialStateMomenta pI) -> Event override;
    // Avoid hiding other operator() overloads from base class
    using VersatileEventGenerator<M, N, 3 * N - 4>::operator();

    /// @brief Get an upper bound on the event weight for a given c.m. energy
    /// @param cmE Total c.m. energy
    /// @return Upper bound on the event weight
    /// @note Each two-body relative momentum is bounded by its maximum with the
    /// parent invariant mass at its upper limit and the daughter at its lower limit.
    /// The result is cached and reused while cmE and each final-state mass are
    /// close (muc::isclose) to their cached values.
    auto WeightUpperBound(double cmE) const -> double;
    /// @brief Get an upper bound on the event weight for given initial-state momenta
    /// @param pI Initial-state 4-momenta
    /// @return Upper bound on the event weight
    auto WeightUpperBound(const InitialStateMomenta& pI) const -> double;

private:
    mutable struct {
        double value;
        double cmE; // = 0 means uninitialized
        std::array<double, N> mass;
    } fWeightUpperBound;
};

} // namespace Mustard::inline Physics::inline Generator

#include "Mustard/Physics/Generator/GENBOD.inl"
