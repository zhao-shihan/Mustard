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
#include "Mustard/Physics/Generator/EventGenerator.h++"
#include "Mustard/Utility/FunctionAttribute.h++"

#include "muc/numeric"

#include "fmt/ranges.h"

#include <algorithm>
#include <array>
#include <source_location>
#include <stdexcept>

namespace Mustard::inline Physics::inline Generator {

/// @class VersatileEventGenerator
/// @brief Base class for N-particle event generators with mutable final states.
///
/// @tparam M Number of initial-state particles (M ≥ 1).
/// @tparam N Number of final-state particles (N ≥ 1).
/// @tparam D Dimension of random state (default or D ≥ Dim(phase space)).
template<int M, int N, int D = -1>
class VersatileEventGenerator : public EventGenerator<M, N, D> {
public:
    /// @brief Construct an event generator.
    /// @param pdgID Array of final-state particle PDG IDs (index order preserved).
    /// @param mass Array of final-state particle masses (index order preserved).
    constexpr VersatileEventGenerator(const std::array<int, N>& pdgID, const std::array<double, N>& mass);

    /// @brief Get final-state PDG IDs.
    /// @return Final-state PDG IDs.
    constexpr auto PDGID() const -> const auto& { return fPDGID; }
    /// @brief Get final-state PDG ID.
    /// @param i Particle index (0 <= i < N).
    /// @return Particle PDG ID.
    constexpr auto PDGID(int i) const -> auto { return fPDGID.at(i); }
    /// @brief Get final-state rest masses.
    /// @return Final-state rest masses.
    constexpr auto Mass() const -> const auto& { return fMass; }
    /// @brief Get final-state rest mass.
    /// @param i Particle index (0 <= i < N).
    /// @return Particle rest mass.
    constexpr auto Mass(int i) const -> auto { return fMass.at(i); }
    /// @brief Get the sum of final-state rest masses.
    /// @return Sum of final-state rest masses.
    constexpr auto SumMass() const -> double { return fSumMass; }

    /// @brief Set final-state PDG IDs.
    /// @param pdgID Array of final-state particle PDG IDs (index order preserved).
    constexpr auto PDGID(const std::array<int, N>& pdgID) -> void { fPDGID = pdgID; }
    /// @brief Set final-state PDG ID.
    /// @param i Particle index (0 <= i < N).
    /// @param pdgID Particle PDG ID.
    constexpr auto PDGID(int i, int pdgID) -> void { fPDGID.at(i) = pdgID; }
    /// @brief Set final-state rest masses.
    /// @param mass Array of final-state particle masses (index order preserved).
    constexpr auto Mass(const std::array<double, N>& mass) -> void;
    /// @brief Set final-state rest mass.
    /// @param i Particle index (0 <= i < N).
    /// @param mass Particle rest mass.
    constexpr auto Mass(int i, double mass) -> void;

protected:
    /// @brief Check if the c.m. energy is sufficient.
    /// @param cmE Total c.m. energy.
    /// @exception std::domain_error If the c.m. energy is insufficient.
    MUSTARD_ALWAYS_INLINE auto CheckCMEnergy(double cmE, const std::source_location& location = std::source_location::current()) const -> void;

protected:
    std::array<int, N> fPDGID;   ///< Final-state PDG IDs.
    std::array<double, N> fMass; ///< Final-state rest masses.
    double fSumMass;             ///< Sum of final-state rest masses.
};

} // namespace Mustard::inline Physics::inline Generator

#include "Mustard/Physics/Generator/VersatileEventGenerator.inl"
