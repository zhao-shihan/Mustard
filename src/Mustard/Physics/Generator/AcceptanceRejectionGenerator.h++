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
#include "Mustard/Math/Random/Distribution/Uniform.h++"
#include "Mustard/Physics/Generator/EventGenerator.h++"

#include "muc/random"

#include "fmt/format.h"

#include <cmath>
#include <concepts>
#include <stdexcept>

namespace Mustard::inline Physics::inline Generator {

namespace impl {

/// @brief Concept for generators usable with AcceptanceRejectionGenerator.
/// @tparam AGenerator Event generator type to be wrapped.
template<typename AGenerator>
concept WeightUpperBoundedGenerator =
    requires {
        typename AGenerator::NInitialState;
        typename AGenerator::NFinalState;
    } and
    std::derived_from<AGenerator, EventGenerator<AGenerator::NInitialState::value, AGenerator::NFinalState::value>> and
    requires(AGenerator& generator, const typename AGenerator::InitialStateMomenta& pI) {
        { generator.WeightUpperBound(pI) } -> std::convertible_to<double>;
    };

} // namespace impl

/// @brief Generator wrapper that produces equal-weight events by acceptance-rejection sampling.
/// @tparam AGenerator Weighted event generator type with a WeightUpperBound member.
/// @note The wrapper holds a non-owning reference to the underlying generator and
///       supports only random-engine-based generation. Precomputed random states
///       cannot be used because acceptance-rejection requires additional random
///       numbers and possibly multiple trials.
template<impl::WeightUpperBoundedGenerator AGenerator>
class AcceptanceRejectionGenerator : public EventGenerator<AGenerator::NInitialState::value, AGenerator::NFinalState::value> {
private:
    using Base = EventGenerator<AGenerator::NInitialState::value, AGenerator::NFinalState::value>;

public:
    /// @brief Generated event type.
    using typename Base::Event;
    /// @brief Initial-state 4-momentum (or container type when M>1).
    using typename Base::InitialStateMomenta;

    /// @brief Construct acceptance-rejection generator.
    /// @param generator Underlying weighted event generator (non-owning).
    explicit AcceptanceRejectionGenerator(AGenerator& generator);

    /// @brief Generate an equal-weight event using the given random number engine.
    /// @param rng Reference to a random number engine.
    /// @param pI Initial-state 4-momenta.
    /// @return Accepted event with weight 1.
    auto operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event override;
    // Avoid hiding other operator() overloads from base class
    using Base::operator();

private:
    AGenerator& fGenerator; ///< Underlying weighted event generator.

    static constexpr int fgMaxAttempts{1'000'000}; ///< Maximum number of acceptance-rejection trials.
};

} // namespace Mustard::inline Physics::inline Generator

#include "Mustard/Physics/Generator/AcceptanceRejectionGenerator.inl"
