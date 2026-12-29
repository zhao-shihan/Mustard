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
//
// GENERATED FILE - DO NOT EDIT.

#pragma once

#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"

#include <iterator>
#include <span>
#include <string_view>

namespace Mustard::Geant4X::inline Physics::inline HadronDecayData {

/// @brief Self-contained snapshots of repaired Geant4 default decay tables.
///
/// These tables cover the non-generated states whose Geant4 default decay
/// tables need a compatibility repair.  Channels are in the exact final
/// validated order with final normalized branching fractions; copied Geant4
/// default base channels are marked FromG4Default and repair fallbacks
/// TechnicalFallback.  The base channels were copied from the validated
/// Geant4 default tables.
/// Phase-space channels are installed with
/// Mustard::Geant4X::PhaseSpaceDecayChannel.
/// The runtime builds these tables without reading live Geant4 default
/// tables, so a Geant4 version or physics-list change cannot silently alter
/// them.  Physics-list coverage is validated after installation against the
/// G4-default tables.
class FixedG4HadronDecayTableData {
public:
    /// @brief Returns all fixed-table channels, grouped by state in final order.
    static constexpr auto ChannelTable() -> auto { return std::span{fgChannelData, fgChannelCount}; }
    /// @brief Returns all fixed G4-default states.
    static constexpr auto StateTable() -> auto { return std::span{fgStateData, fgStateCount}; }
    /// @brief Returns the number of fixed channels.
    static constexpr auto ChannelCount() -> auto { return fgChannelCount; }
    /// @brief Returns the number of fixed states.
    static constexpr auto StateCount() -> auto { return fgStateCount; }
    /// @brief Returns the SHA-256 of the canonical table payload, not of this header file.
    static constexpr auto DataSHA256() -> auto { return fgDataSHA256; }

private:
    static constexpr int fgChannelCount{213};
    static constexpr int fgStateCount{48};
    static constexpr std::string_view fgDataSHA256{"59f6bd849583bb8fd601003fc6fea3b84cebec98845089224445b2eb2cbd3783"};

    // clang-format off
    static constexpr ChannelData fgChannelData[]{
        // f0(500)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // h1(1170)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi+", "pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        // a1(1260)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.45},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.45},
        // a1(1260)-
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.45},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.45},
        // a1(1260)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.45},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.45},
        // eta(1295)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"eta", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"eta", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.6666666666666666},
        // pi(1300)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi+", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi+", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        // pi(1300)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        // pi(1300)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi0", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi0", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        // f0(1370)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.35},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}}, 0.35},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // f1(1420)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "kaon-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.08333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon0", "anti_kaon0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.08333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "anti_kaon0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon-", "kaon0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // eta(1405)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"rho+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // h1(1380)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        // omega(1420)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // rho(1450)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi0", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi+", "pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // rho(1450)-
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi-", "pi0", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi-", "pi-", "pi+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // rho(1450)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        // eta(1475)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"eta", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"eta", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.13333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "kaon-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon0", "anti_kaon0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "anti_kaon0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon-", "kaon0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.05},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.05},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.05},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.05},
        // anti_k(1460)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_k_star0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        // k(1460)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // k(1460)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_k_star0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // k(1460)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        // eta2(1645)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "kaon-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon0", "anti_kaon0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "anti_kaon0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon-", "kaon0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "a2(1320)0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "a2(1320)-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "a2(1320)+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        // omega3(1670)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"omega", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"omega", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // omega(1650)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"omega", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"omega", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // phi(1680)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.05},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.05},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "kaon-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon0", "anti_kaon0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "anti_kaon0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon-", "kaon0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.2},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.2},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.2},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.2},
        // rho(1700)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.11627906976744187},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho+", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho0", "pi+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho+", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho-", "pi+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "eta", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.23255813953488375},
        // rho(1700)-
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.11627906976744187},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho0", "pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho+", "pi-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "eta", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.23255813953488375},
        // rho(1700)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.11627906976744187},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho0", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho+", "pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "eta", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.23255813953488375},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"rho0", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1627906976744186},
        // f0(1710)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0S", "kaon0S", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"eta", "eta", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.2},
        // anti_k2(1770)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_k2_star(1430)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k2_star(1430)-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.6666666666666666},
        // k2(1770)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k2_star(1430)0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.6666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k2_star(1430)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // k2(1770)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_k2_star(1430)0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.6666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k2_star(1430)-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // k2(1770)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k2_star(1430)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k2_star(1430)+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.6666666666666666},
        // f2(1810)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"eta", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"eta", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // eta2(1870)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}}, 0.25},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "a2(1320)0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "a2(1320)-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "a2(1320)+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        // anti_k2_star(1980)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // k2_star(1980)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // k2_star(1980)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // k2_star(1980)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 5.551115123125783e-17},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // anti_xi(1690)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_xi0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // anti_xi(1690)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_xi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // xi(1690)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"xi0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // xi(1690)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"xi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // anti_xi(1950)-
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_xi0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_xi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_lambda", "kaon+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma0", "kaon+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma-", "kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // anti_xi(1950)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_xi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_xi-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_lambda", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma+", "kaon+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma0", "kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // xi(1950)-
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"xi0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"xi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"lambda", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma0", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma-", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // xi(1950)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"xi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"xi-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"lambda", "kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.5},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma+", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma0", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
    };

    static constexpr StateData fgStateData[]{
        {"f0(500)", 9000221, true, 0, 2},
        {"h1(1170)", 10223, true, 2, 5},
        {"a1(1260)+", 20213, true, 7, 3},
        {"a1(1260)-", -20213, true, 10, 3},
        {"a1(1260)0", 20113, true, 13, 3},
        {"eta(1295)", 100221, true, 16, 3},
        {"pi(1300)+", 100211, true, 19, 5},
        {"pi(1300)-", -100211, true, 24, 5},
        {"pi(1300)0", 100111, true, 29, 5},
        {"f0(1370)", 30221, true, 34, 6},
        {"f1(1420)", 20333, true, 40, 9},
        {"eta(1405)", 9020221, true, 49, 2},
        {"h1(1380)", 10333, true, 51, 5},
        {"omega(1420)", 100223, true, 56, 4},
        {"rho(1450)+", 100213, true, 60, 3},
        {"rho(1450)-", -100213, true, 63, 3},
        {"rho(1450)0", 100113, true, 66, 3},
        {"eta(1475)", 100331, true, 69, 10},
        {"anti_k(1460)0", -100311, true, 79, 5},
        {"k(1460)+", 100321, true, 84, 5},
        {"k(1460)-", -100321, true, 89, 5},
        {"k(1460)0", 100311, true, 94, 5},
        {"eta2(1645)", 10225, true, 99, 8},
        {"omega3(1670)", 227, true, 107, 6},
        {"omega(1650)", 30223, true, 113, 6},
        {"phi(1680)", 100333, true, 119, 10},
        {"rho(1700)+", 30213, true, 129, 6},
        {"rho(1700)-", -30213, true, 135, 6},
        {"rho(1700)0", 30113, true, 141, 6},
        {"f0(1710)", 10331, true, 147, 3},
        {"anti_k2(1770)0", -10315, true, 150, 3},
        {"k2(1770)+", 10325, true, 153, 3},
        {"k2(1770)-", -10325, true, 156, 3},
        {"k2(1770)0", 10315, true, 159, 3},
        {"f2(1810)", 9030225, true, 162, 6},
        {"eta2(1870)", 10335, true, 168, 5},
        {"anti_k2_star(1980)0", -100315, true, 173, 4},
        {"k2_star(1980)+", 100325, true, 177, 4},
        {"k2_star(1980)-", -100325, true, 181, 4},
        {"k2_star(1980)0", 100315, true, 185, 4},
        {"anti_xi(1690)-", -23314, true, 189, 1},
        {"anti_xi(1690)0", -23324, true, 190, 1},
        {"xi(1690)-", 23314, true, 191, 1},
        {"xi(1690)0", 23324, true, 192, 1},
        {"anti_xi(1950)-", -33314, true, 193, 5},
        {"anti_xi(1950)0", -33324, true, 198, 5},
        {"xi(1950)-", 33314, true, 203, 5},
        {"xi(1950)0", 33324, true, 208, 5},
    };
    // clang-format on
};

static_assert(ssize(FixedG4HadronDecayTableData::ChannelTable()) == FixedG4HadronDecayTableData::ChannelCount());
static_assert(ssize(FixedG4HadronDecayTableData::StateTable()) == FixedG4HadronDecayTableData::StateCount());

} // namespace Mustard::Geant4X::inline Physics::inline HadronDecayData
