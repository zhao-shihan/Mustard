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

#include "Mustard/Env/MonteCarloEnv.h++"
#include "Mustard/Math/Random/Distribution/Uniform.h++"
#include "Mustard/Math/Vector.h++"
#include "Mustard/Utility/ClassSemanticHelper.h++"

#include "muc/numeric"
#include "muc/random"

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace Mustard::inline Physics::inline Generator {

/// @class EventGenerator
/// @brief Base class for M-to-N event generators
///
/// Abstract base class for generating events with M-body initial state
/// and N-body final state.
/// Provides common interface for event generation.
///
/// D = -1: The base class.
/// D >= 3N-4: Can uses fixed-size arrays of pre-generated random numbers.
///
/// @tparam M Number of initial-state particles (M ≥ 1)
/// @tparam N Number of final-state particles (N ≥ 1)
/// @tparam D Dimension of random state (default or D ≥ Dim(phase space))
template<int M, int N, int D = -1>
    requires(M >= 1 and N >= 1 and (D == -1 or D >= 3 * N - 4))
class EventGenerator;

/// @class EventGenerator<M, N>
/// @brief Specialization for random-engine-based generator
///
/// Draws flat random numbers from a random number engine.
///
/// @tparam M Number of initial-state particles (M ≥ 1)
/// @tparam N Number of final-state particles (N ≥ 1)
template<int M, int N>
class EventGenerator<M, N> : public VirtualMoveOnlyBase {
public:
    /// @brief Number of initial-state particles as an integral constant type
    using NInitialState = std::integral_constant<int, M>;
    /// @brief Initial-state 4-momentum (or container type when M>1)
    using InitialStateMomenta = std::conditional_t<M == 1, VectorLor,
                                                   std::array<VectorLor, M>>;
    /// @brief Number of final-state particles as an integral constant type
    using NFinalState = std::integral_constant<int, N>;
    /// @brief Final-state 4-momentum container type
    using FinalStateMomenta = std::array<VectorLor, N>;
    /// @brief Generated event type
    struct Event {
        double weight;            ///< Event weight
        std::array<int, N> pdgID; ///< Particle PDG IDs
        FinalStateMomenta p;      ///< Particle 4-momenta
    };

public:
    /// @brief Generate event according to initial state
    /// @param rng Reference to a random number engine
    /// @param pI Initial-state 4-momenta (maybe ignored, depend on specific generator)
    /// @return Generated event
    virtual auto operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event = 0;
    /// @brief Generate event according to initial state using the unified random engine of the environment
    /// @param pI Initial-state 4-momenta (maybe ignored, depend on specific generator)
    /// @return Generated event
    auto operator()(const InitialStateMomenta& pI) -> Event;
    /// @brief Generate event in c.m. frame.
    /// This overload is intended for generators with fixed c.m. energy (e.g. decay).
    /// @param rng Reference to a random number engine
    /// @return Generated event
    auto operator()(muc::rng_ref rng = Env::RandomEngine()) -> Event;

protected:
    /// @brief Calculate c.m. energy from initial state
    /// @param pI Initial-state 4-momenta
    /// @return Total c.m. energy (invariant mass)
    static auto CalculateCMEnergy(const InitialStateMomenta& pI) -> double;
    /// @brief Calculate boost from c.m. frame to lab frame
    /// @param pI Initial-state 4-momenta
    /// @return Boost from c.m. frame to lab frame
    static auto CalculateBoost(const InitialStateMomenta& pI) -> Vector3D;
    /// @brief Boost initial state to c.m. frame
    ///
    /// Transforms initial-state momenta to c.m. frame:
    ///   - For 1-body initial state: resets momentum to (m,0,0,0).
    ///   - For multiple-body initial state: boosts to zero-momentum frame.
    ///
    /// @param pI Initial-state 4-momenta (modified in-place)
    /// @return Boost vector (β) from c.m. frame to lab frame
    ///
    /// @note Return value should be saved for `BoostToLabFrame` call.
    /// @warning Always called before event generation in c.m. frame.
    [[nodiscard]] static auto BoostToCMFrame(InitialStateMomenta& pI) -> Vector3D;
    /// @brief Boost final state to lab frame
    ///
    /// Applies inverse boost to return final state from c.m. frame to lab frame.
    ///
    /// @param beta Boost vector returned from `BoostToCMFrame` call
    /// @param pF Final-state 4-momenta (modified in-place)
    ///
    /// @note Must use the β returned by `BoostToCMFrame` for correct transformation.
    /// @warning Always called after event generation in c.m. frame.
    static auto BoostToLabFrame(Vector3D beta, FinalStateMomenta& pF) -> void;
};

template<int M, int N, int D>
    requires(M >= 1 and N >= 1 and (D == -1 or D >= 3 * N - 4))
class EventGenerator : public EventGenerator<M, N> {
public:
    /// @brief Initial-state 4-momentum (or container type when M>1)
    using typename EventGenerator<M, N>::InitialStateMomenta;
    /// @brief Generated event type
    using typename EventGenerator<M, N>::Event;
    /// @brief Random state container type
    using RandomState = std::array<double, D>;

public:
    /// @brief Generate event according to initial state using precomputed random numbers
    /// @param u Flat random numbers in [0, 1) (D values required)
    /// @param pI Initial-state 4-momenta (maybe ignored, depend on specific generator)
    /// @return Generated event
    virtual auto operator()(const RandomState& u, InitialStateMomenta pI) -> Event = 0;
    /// @brief Generate event in c.m. frame using precomputed random numbers.
    /// This overload is intended for generators with fixed c.m. energy (e.g. decay).
    /// @param u Flat random numbers in [0, 1) (D values required)
    /// @return Generated event
    auto operator()(const RandomState& u) -> Event;

    /// @brief Generate event according to initial state
    /// @param rng Reference to a random number engine
    /// @param pI Initial-state 4-momenta (maybe ignored, depend on specific generator)
    /// @return Generated event
    virtual auto operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event override;
    // Avoid hiding other operator() overloads from base class
    using EventGenerator<M, N>::operator();
};

} // namespace Mustard::inline Physics::inline Generator

#include "Mustard/Physics/Generator/EventGenerator.inl"
