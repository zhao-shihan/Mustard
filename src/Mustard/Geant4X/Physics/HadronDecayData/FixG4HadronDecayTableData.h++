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
class FixG4HadronDecayTableData {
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
    static constexpr int fgChannelCount{332};
    static constexpr int fgStateCount{56};
    static constexpr std::string_view fgDataSHA256{"eef04420a54c86aa4ad8a90eb5a8517e0995db7396ad790b966d9fd35c7cf368"};

    // clang-format off
    static constexpr ChannelData fgChannelData[]{
        // N(1900)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta++", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.008333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.55},
        // N(1900)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.008333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.55},
        // N(1990)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta++", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"lambda", "kaon+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // N(1990)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"lambda", "kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // N(2090)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // N(2090)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // N(2190)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta++", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.024999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        // N(2190)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.024999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        // N(2220)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta++", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // N(2220)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // N(2250)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta++", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // N(2250)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"N(1440)+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"delta+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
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
        // anti_N(1900)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta++", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.008333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.55},
        // anti_N(1900)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.008333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.55},
        // anti_N(1990)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta++", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_lambda", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // anti_N(1990)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_lambda", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // anti_N(2090)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // anti_N(2090)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // anti_N(2190)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta++", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.024999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        // anti_N(2190)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.049999999999999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.024999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.075},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        // anti_N(2220)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta++", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // anti_N(2220)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.175},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // anti_N(2250)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta++", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_proton", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // anti_N(2250)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_N(1440)+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.025},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.15},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_delta+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"anti_neutron", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        // anti_k(1460)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_k_star0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        // anti_k2_star(1980)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // anti_lambda(2100)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_lambda", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // anti_lambda(2110)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma+", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_sigma-", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "kaon+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_proton", "k_star+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.225},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_neutron", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.225},
        // anti_xi(1690)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_xi0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // anti_xi(1690)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"anti_xi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // eta2(1645)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "kaon-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon0", "anti_kaon0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.016666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "anti_kaon0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon-", "kaon0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "a2(1320)0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "a2(1320)-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "a2(1320)+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3},
        // f0(1370)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.03333333333333333},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.06666666666666667},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}}, 0.35},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 4, {"pi+", "pi-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}}, 0.35},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.1},
        // f0(500)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"gamma", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.9999999989999999},
        // f1(1420)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "kaon-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.08333333324999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon0", "anti_kaon0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.08333333324999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon+", "anti_kaon0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"kaon-", "kaon0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.12499999987499999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.12499999987499999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.12499999987499999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.12499999987499999},
        // h1(1170)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "gamma", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi+", "pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.0999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.29999999969999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.29999999969999996},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.29999999969999996},
        // h1(1380)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        // k(1460)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "kaon+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star0", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        // k(1460)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_k_star0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        // k(1460)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"k_star0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        // k2_star(1980)+
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // k2_star(1980)-
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"anti_kaon0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon-", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // k2_star(1980)0
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.39999999999999997},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.19999999999999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"kaon0", "omega", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.4},
        // lambda(2100)
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"lambda", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // lambda(2110)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"sigma-", "pi+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.09999999999999999},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "kaon-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "anti_kaon0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.125},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"proton", "k_star-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.225},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"neutron", "anti_k_star0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.225},
        // omega(1650)
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"omega", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666666666666},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"omega", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.3333333333333333},
        // pi(1300)+
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi+", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi+", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi+", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        // pi(1300)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi-", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi-", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi-", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi0", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        // pi(1300)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 9.99999999e-10},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi0", "pi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.16666666649999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 3, {"pi0", "pi+", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.33333333299999995},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi+", "rho-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
        {ChannelClass::PhaseSpace, ChannelType::FromG4Default, 2, {"pi-", "rho+", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 0.24999999974999998},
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
        // xi(1690)-
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"xi0", "pi-", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
        // xi(1690)0
        {ChannelClass::PhaseSpace, ChannelType::TechnicalFallback, 2, {"xi0", "pi0", {}, {}, {}, {}, {}, {}, {}, {}, {}, {}}, 1.0},
    };

    static constexpr StateData fgStateData[]{
        {"N(1900)+", 42124, true, 0, 8},
        {"N(1900)0", 41214, true, 8, 8},
        {"N(1990)+", 12218, true, 16, 12},
        {"N(1990)0", 12118, true, 28, 12},
        {"N(2090)+", 52214, true, 40, 1},
        {"N(2090)0", 52114, true, 41, 1},
        {"N(2190)+", 2128, true, 42, 11},
        {"N(2190)0", 1218, true, 53, 11},
        {"N(2220)+", 100002210, true, 64, 9},
        {"N(2220)0", 100002110, true, 73, 9},
        {"N(2250)+", 100012210, true, 82, 11},
        {"N(2250)0", 100012110, true, 93, 11},
        {"a1(1260)+", 20213, true, 104, 3},
        {"a1(1260)-", -20213, true, 107, 3},
        {"a1(1260)0", 20113, true, 110, 3},
        {"anti_N(1900)+", -42124, true, 113, 8},
        {"anti_N(1900)0", -41214, true, 121, 8},
        {"anti_N(1990)+", -12218, true, 129, 12},
        {"anti_N(1990)0", -12118, true, 141, 12},
        {"anti_N(2090)+", -52214, true, 153, 1},
        {"anti_N(2090)0", -52114, true, 154, 1},
        {"anti_N(2190)+", -2128, true, 155, 11},
        {"anti_N(2190)0", -1218, true, 166, 11},
        {"anti_N(2220)+", -100002210, true, 177, 9},
        {"anti_N(2220)0", -100002110, true, 186, 9},
        {"anti_N(2250)+", -100012210, true, 195, 11},
        {"anti_N(2250)0", -100012110, true, 206, 11},
        {"anti_k(1460)0", -100311, true, 217, 5},
        {"anti_k2_star(1980)0", -100315, true, 222, 3},
        {"anti_lambda(2100)", -3128, true, 225, 1},
        {"anti_lambda(2110)", -23126, true, 226, 7},
        {"anti_xi(1690)-", -23314, true, 233, 1},
        {"anti_xi(1690)0", -23324, true, 234, 1},
        {"eta2(1645)", 10225, true, 235, 7},
        {"f0(1370)", 30221, true, 242, 6},
        {"f0(500)", 9000221, true, 248, 2},
        {"f1(1420)", 20333, true, 250, 9},
        {"h1(1170)", 10223, true, 259, 5},
        {"h1(1380)", 10333, true, 264, 5},
        {"k(1460)+", 100321, true, 269, 5},
        {"k(1460)-", -100321, true, 274, 5},
        {"k(1460)0", 100311, true, 279, 5},
        {"k2_star(1980)+", 100325, true, 284, 3},
        {"k2_star(1980)-", -100325, true, 287, 3},
        {"k2_star(1980)0", 100315, true, 290, 3},
        {"lambda(2100)", 3128, true, 293, 1},
        {"lambda(2110)", 23126, true, 294, 7},
        {"omega(1650)", 30223, true, 301, 5},
        {"pi(1300)+", 100211, true, 306, 5},
        {"pi(1300)-", -100211, true, 311, 5},
        {"pi(1300)0", 100111, true, 316, 5},
        {"rho(1450)+", 100213, true, 321, 3},
        {"rho(1450)-", -100213, true, 324, 3},
        {"rho(1450)0", 100113, true, 327, 3},
        {"xi(1690)-", 23314, true, 330, 1},
        {"xi(1690)0", 23324, true, 331, 1},
    };
    // clang-format on
};

static_assert(ssize(FixG4HadronDecayTableData::ChannelTable()) == FixG4HadronDecayTableData::ChannelCount());
static_assert(ssize(FixG4HadronDecayTableData::StateTable()) == FixG4HadronDecayTableData::StateCount());

} // namespace Mustard::Geant4X::inline Physics::inline HadronDecayData
