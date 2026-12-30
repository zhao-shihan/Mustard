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

#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"
#include "Mustard/Geant4X/Physics/HadronDecayMessenger.h++"

#include "G4VPhysicsConstructor.hh"

#include <span>
#include <string>
#include <vector>

class G4DecayTable;
class G4ParticleDefinition;
class G4VDecayChannel;

namespace Mustard::Geant4X::inline Physics {

/// @brief Physics constructor building, validating, installing and restoring the generated and fixed G4-default hadron decay tables.
///
/// `ConstructParticle` builds the tables and installs them when enabled (the
/// retained tables are built even while disabled, so a later Idle
/// `Enable(true)` can swap them in without rebuilding). `ConstructProcess` is
/// intentionally a no-op because the Geant4 `Decay` process remains in place.
/// Register this constructor after the reference decay physics and before
/// `HadronDecayMakeSpinPhysics`.
///
/// It reads `PDGHadronDecayData` and `FixedG4HadronDecayData`,
/// builds Geant4 decay tables in the validated channel order, and swaps them
/// into the live particle definitions with `G4ParticleDefinition::SetDecayTable`.
/// It is deliberately independent of the physics list: absent particles are
/// skipped with a warning, and a post-install check warns about issues in the
/// installed replacement tables instead of failing closed. Missing expected
/// states and installed-table issues are warnings; corrupted table data is
/// still fatal.
///
/// Ownership is raw and non-owning. Both the captured original tables and the
/// replacement tables are retained for the process lifetime; no table that a
/// particle definition may reference is deleted. Geant4 may skip deleting its
/// current tables at process exit (PART117), so both sets may be intentionally
/// leaked. The lifetime contract is one particle table per process (Mustard's
/// serial run manager / one table per MPI process); a multithreaded run manager
/// with per-worker particle tables is not supported.
///
/// The unified UI commands `/Mustard/Physics/HadronDecay/{Enable,Status,Dump,
/// Version}` are delivered to this constructor by `HadronDecayMessenger`.
/// They are available in `PreInit` and `Idle`. Every instance registers with
/// the messenger, so all live instances receive these commands.
class HadronDecayPhysics : public G4VPhysicsConstructor {
public:
    explicit HadronDecayPhysics(int verbose);

    /// @brief Build and install the hadron decay tables according to the enable state.
    auto ConstructParticle() -> void override { Install(); }
    /// @brief Nothing to do: the Geant4 `Decay` process is kept.
    auto ConstructProcess() -> void override {}

    /// @brief Build and validate all available tables once; install them when enabled.
    /// A disabled physics constructor still builds and validates its retained
    /// tables, so a later `Enable(true)` can swap them in without rebuilding.
    auto Install() -> void;
    /// @brief Record the enable flag and swap/restore immediately if tables are built.
    auto Enable(bool enabled) -> void;
    /// @brief Return whether the generated and fixed G4-default tables are requested to be active.
    auto Enabled() const -> bool { return fEnabled; }
    /// @brief Return whether the generated and fixed G4-default tables are currently installed.
    auto Installed() const -> bool { return fInstalled; }
    /// @brief Print the installation state, counts, provenance and check summary.
    auto Status() const -> void;
    /// @brief Print the effective channels of the installed/retained tables.
    auto Dump() const -> void;
    /// @brief Print the data provenance and Geant4 version.
    auto Version() const -> void;

private:
    struct TableCheck {
        double sumBR{};
        bool anyOpenNominal{};
        bool anyOpenFloor{};
        bool shortLivedLimitViolation{};
        bool unknownClass{};
    };

    struct CheckResult {
        int totalTables{};
        int hadronTables{};
        int shortLivedTables{};
        int installedTables{};
        int installedHadronTables{};
        int emptyTables{};
        int zeroBRTables{};
        int noOpenNominal{};
        int noOpenFloor{};
        int shortLivedLimitViolations{};
        int unknownClasses{};
    };

    struct AppliedTable {
        G4ParticleDefinition* particle;
        G4DecayTable* original;
        G4DecayTable* replacement;
        int channelCount;
        bool generated;
    };

    struct SkippedState {
        std::string name;
        std::string reason;
    };

    auto Apply() -> void;
    auto Restore() -> void;
    auto CheckLiveTables() const -> CheckResult;
    auto CheckAndWarn() -> void;

    static auto BuildTable(const G4ParticleDefinition& parent, const StateData& state, std::span<const ChannelData> channels,
                           bool shortLived, bool fixedG4Table, std::string& skipReason) -> G4DecayTable*;
    static auto DecayChannelAllowed(const G4VDecayChannel& channel) -> bool;
    static auto CompileTimeG4Version() -> std::string;
    static auto CheckLiveTable(const G4ParticleDefinition& particle, const G4DecayTable& table) -> TableCheck;

private:
    bool fEnabled;
    bool fBuilt;
    bool fInstalled;
    std::vector<AppliedTable> fApplied;
    std::vector<SkippedState> fSkipped;
    std::vector<std::string> fInstallWarnings;
    CheckResult fCheck;
    bool fCheckValid;
    HadronDecayMessenger::Register<HadronDecayPhysics> fMessengerRegister;
};

} // namespace Mustard::Geant4X::inline Physics
