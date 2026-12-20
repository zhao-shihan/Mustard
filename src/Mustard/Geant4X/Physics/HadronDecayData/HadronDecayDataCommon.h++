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

#include <array>
#include <cstdint>
#include <string_view>

namespace Mustard::Geant4X::inline Physics::inline HadronDecayData {

/// @brief Geant4 decay channel class used to build a channel.
enum struct ChannelClass : std::int_least8_t {
    PhaseSpace,    ///< Mustard::Geant4X::PhaseSpaceDecayChannel.
    KL3,           ///< G4KL3DecayChannel.
    Dalitz,        ///< G4DalitzDecayChannel.
    NeutronBeta,   ///< G4NeutronBetaDecayChannel.
    PionRadiative, ///< G4PionRadiativeDecayChannel.
};

/// @brief Origin of a channel record.
enum struct ChannelType : std::int_least8_t {
    Physical,          ///< Physical channel in a generated PDG table.
    TechnicalFallback, ///< Synthetic technical fallback in a generated PDG table or a fixed G4-default table.
    FromG4Default,     ///< Copied Geant4 default base channel in a fixed G4-default table.
};

/// @brief One G4-facing decay channel.
struct ChannelData {
    ChannelClass channelClass;                     ///< Geant4 decay channel class.
    ChannelType channelType;                       ///< Channel origin.
    int daughterCount;                             ///< Number of valid daughterName entries.
    std::array<std::string_view, 12> daughterName; ///< G4 daughter names in the constructor/table order; unused entries are empty.
    double branchingRatio;                         ///< Final G4-facing branching fraction, normalized over the table.
};

/// @brief One G4 decay-table state.
struct StateData {
    std::string_view parentName; ///< Geant4 parent particle name.
    int pdgID;                   ///< PDG encoding of the parent particle.
    bool shortLived;             ///< Geant4 short-lived flag used to select the short-lived daughter limit.
    int firstChannel;            ///< Index of the first channel in ChannelTable().
    int channelCount;            ///< Number of channels belonging to this state.
};

/// @brief Shared runtime constants for the generated hadron decay tables.
///
/// PhaseSpace channels are built with
/// Mustard::Geant4X::PhaseSpaceDecayChannel, which implements a custom
/// sampler-consistent IsOKWithParentMass predicate and samples unstable
/// daughter masses with the truncated Breit-Wigner convention for every
/// multiplicity up to PhaseSpaceMaxDaughters() daughters.  Two daughters
/// is the implicit class minimum.
///
/// PhaseSpaceMaxDaughters() is the phase-space maximum daughter count.
/// ShortLivedDecayMaxDaughters() is the G4KineticTrack/cascade transport
/// daughter limit for short-lived particles.  A short-lived phase-space
/// channel obeys min(ShortLivedDecayMaxDaughters(), PhaseSpaceMaxDaughters()).
/// DynamicMassFloorFactor() scales the parent width in the dynamic
/// opening-mass floor and equals the G4VDecayChannel rangeMass.
/// DynamicMassRelativeWidthThreshold() is the relative daughter-width threshold
/// used to decide whether a phase-space channel has a broad daughter.
class HadronDecayDataCommon {
public:
    /// @brief Returns the phase-space maximum daughter count.
    static constexpr auto PhaseSpaceMaxDaughters() -> auto { return fgPhaseSpaceMaxDaughters; }
    /// @brief Returns the short-lived decay daughter limit (G4KineticTrack/cascade transport limit).
    static constexpr auto ShortLivedDecayMaxDaughters() -> auto { return fgShortLivedDecayMaxDaughters; }
    /// @brief Returns the dynamic-mass floor factor applied to the parent width.
    static constexpr auto DynamicMassFloorFactor() -> auto { return fgDynamicMassFloorFactor; }
    /// @brief Returns the relative daughter-width threshold for broad-daughter sampling.
    static constexpr auto DynamicMassRelativeWidthThreshold() -> auto { return fgDynamicMassRelativeWidthThreshold; }
    /// @brief Returns the PDG edition of the source tables.
    static constexpr auto PDGEdition() -> auto { return fgPDGEdition; }
    /// @brief Returns the Geant4 version for which the tables were validated.
    static constexpr auto G4Version() -> auto { return fgG4Version; }

private:
    static constexpr int fgPhaseSpaceMaxDaughters{12};
    static constexpr int fgShortLivedDecayMaxDaughters{4};
    static constexpr double fgDynamicMassFloorFactor{2.5};
    static constexpr double fgDynamicMassRelativeWidthThreshold{0.001};
    static constexpr std::string_view fgPDGEdition{"2026"};
    static constexpr std::string_view fgG4Version{"11.5.0"};
};

static_assert(HadronDecayDataCommon::ShortLivedDecayMaxDaughters() <= HadronDecayDataCommon::PhaseSpaceMaxDaughters());
static_assert(HadronDecayDataCommon::DynamicMassFloorFactor() > 0.0);
static_assert(HadronDecayDataCommon::DynamicMassRelativeWidthThreshold() > 0.0);

} // namespace Mustard::Geant4X::inline Physics::inline HadronDecayData
