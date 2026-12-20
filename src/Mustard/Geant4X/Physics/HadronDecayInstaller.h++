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
#include "Mustard/Utility/ClassSemanticHelper.h++"

#include <span>
#include <string>
#include <vector>

class G4DecayTable;
class G4ParticleDefinition;
class G4VDecayChannel;

namespace Mustard::Geant4X::inline Physics {

/// @brief Builds, validates, installs and restores the generated and fixed G4-default hadron decay tables.
///
/// The installer is not a Geant4 physics constructor or process. It reads
/// `PDGHadronDecayData` and `FixG4HadronDecayTableData`, builds Geant4 decay
/// tables in the validated channel order, and swaps them into the live particle
/// definitions with `G4ParticleDefinition::SetDecayTable`.
///
/// The installer is deliberately independent of the physics list: absent
/// particles are skipped with a warning, and a post-install check warns about
/// residual live-table issues on an unvalidated physics list instead of
/// failing closed. Missing expected states and installed-table issues are
/// warnings; corrupted table data is still fatal.
///
/// Ownership is raw and non-owning. Both the captured original tables and the
/// replacement tables are retained for the process lifetime; the installer
/// never deletes a table that a particle definition may reference. Geant4 may
/// skip deleting its current tables at process exit (PART117), so both sets
/// may be intentionally leaked. The lifetime contract is one particle table
/// per process (Mustard's serial run manager / one table per MPI process); a
/// multithreaded run manager with per-worker particle tables is not supported.
class HadronDecayInstaller : public NoncopyableBase {
public:
    HadronDecayInstaller();

    /// @brief Build and validate all available tables once; install them when enabled.
    /// A disabled installer still builds and validates its retained tables, so a
    /// later `Enable(true)` can swap them in without rebuilding.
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
    auto Apply() -> void;
    auto Restore() -> void;
    auto CheckAndWarn() -> void;

    static auto BuildTable(const G4ParticleDefinition& parent, const StateData& state, std::span<const ChannelData> channels,
                           bool shortLived, bool fixedG4Table, std::string& skipReason) -> G4DecayTable*;
    static auto DecayChannelAllowed(const G4VDecayChannel& channel) -> bool;
    static auto CompileTimeG4Version() -> std::string;

    struct TableCheck {
        double sumBR{};
        bool anyOpenNominal{};
        bool anyOpenFloor{};
        bool shortLivedLimitViolation{};
        bool unknownClass{};
    };

    struct CheckResult {
        /// @brief Number of live tables (structural context).
        int totalTables{};
        /// @brief Number of live hadron tables (structural context).
        int hadronTables{};
        /// @brief Number of live short-lived tables (structural context).
        int shortLivedTables{};
        /// @brief Number of replacement tables checked for issues.
        int installedTables{};
        /// @brief Number of replacement hadron tables checked for issues.
        int installedHadron{};
        /// @brief Issue counts below cover only the replacement tables installed by this installer.
        int emptyTables{};
        int zeroBRTables{};
        int noOpenNominal{};
        int noOpenFloor{};
        int shortLivedLimitViolations{};
        int unknownClasses{};
    };

    static auto CheckLiveTable(const G4ParticleDefinition& particle, const G4DecayTable& table) -> TableCheck;
    auto CheckLiveTables() -> CheckResult;

private:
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

private:
    bool fEnabled;
    bool fBuilt;
    bool fInstalled;
    std::vector<AppliedTable> fApplied;
    std::vector<SkippedState> fSkipped;
    std::vector<std::string> fInstallWarnings;
    CheckResult fCheck;
    bool fCheckValid;
};

} // namespace Mustard::Geant4X::inline Physics
