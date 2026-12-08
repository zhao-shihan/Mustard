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

#include "Mustard/Geant4X/Physics/PDGHadronDecayMessenger.h++"

#include "G4VPhysicsConstructor.hh"

#include "gtl/phmap.hpp"

#include <cstddef>
#include <string>
#include <string_view>

class G4DecayTable;
class G4ParticleDefinition;
class G4VDecayChannel;

namespace Mustard::Geant4X::inline Physics {

/// @brief Physics constructor installing the PDG hadron decay tables.
/// Two generated tables are installed by this physics constructor: the unified
/// light hadron table (`PDGLightHadronDecayData.h++`, 76 states/429 channels/4
/// kept Geant4 default states) and the unified heavy-flavour table
/// (`PDGHeavyHadronDecayData.h++`, 45 states/1610 channels/8 kept Geant4 dummy
/// states). Both generated headers live next to this file and declare the same
/// public types (`ChannelClass`, `ModelFlag`, `ChannelData`, `StateData`,
/// `KeptG4State`); only the heavy `StateData` carries the profile-specific
/// `keptG4Dummy` column. Both tables are enabled by default.
/// The tables are installed during `ConstructParticle`. The application
/// registers this physics constructor last for a well-defined order; correctness
/// requires only the reference-list decay physics before it, which creates the
/// particle definitions and their default decay tables. The decay-with-spin
/// processes are installed later, in their own `ConstructProcess`, and are left
/// untouched here.
/// The generated tables and the Geant4 default tables they replace are both kept
/// alive for the whole process and are only swapped via
/// `G4ParticleDefinition::SetDecayTable`; this class never deletes them, so
/// enable/disable cannot cause a double free or a use-after-free. The table that
/// is current when the process exits is deleted by the particle definition; the
/// other set is a bounded, intentional end-of-process leak.
/// This class registers itself with `PDGHadronDecayMessenger` in its constructor,
/// so the six `/Mustard/Physics/PDGHadronDecay/{Light,Heavy}{Enable,Status,Dump}`
/// commands exist as soon as the physics list is built, before the session
/// executes any macro command. The UI handler methods below are called by that
/// messenger and are not meant to be called directly by the application.
/// Lifetime contract: exactly one particle table per process, and no other
/// component may replace the decay tables of the handled states for the process
/// lifetime. This matches Mustard's serial `G4RunManager` (one particle table per
/// MPI process); a multithreaded run manager, which would give each worker its
/// own particle table, is not supported.
class PDGHadronDecayPhysics final : public G4VPhysicsConstructor {
public:
    explicit PDGHadronDecayPhysics(int verbose);

    auto ConstructParticle() -> void override;
    /// @brief Nothing to do: the decay tables are installed by `ConstructParticle`.
    auto ConstructProcess() -> void override {}

    /// @brief UI handler: enable or disable the light PDG hadron decay tables.
    auto LightEnable(bool enabled) -> void { Enable(TableType::Light, enabled); }
    /// @brief UI handler: print the light table state, counts and kept states.
    auto LightStatus() const -> void { Status(TableType::Light); }
    /// @brief UI handler: print the effective light decay channels.
    auto LightDump() const -> void { Dump(TableType::Light); }
    /// @brief UI handler: enable or disable the heavy-flavour PDG decay tables.
    auto HeavyEnable(bool enabled) -> void { Enable(TableType::Heavy, enabled); }
    /// @brief UI handler: print the heavy-flavour table state, counts and kept states.
    auto HeavyStatus() const -> void { Status(TableType::Heavy); }
    /// @brief UI handler: print the effective heavy-flavour decay channels.
    auto HeavyDump() const -> void { Dump(TableType::Heavy); }

private:
    /// @brief Which generated table a shared table operation applies to.
    enum struct TableType {
        Light, ///< The unified light hadron table.
        Heavy  ///< The unified heavy-flavour table.
    };

    /// @brief State of one generated table.
    struct TableState {
        bool enable;                                                              ///< Whether the profile is enabled.
        bool installed;                                                           ///< Whether the generated tables are installed.
        int installedChannels;                                                    ///< Number of channels in the installed generated tables.
        gtl::flat_hash_map<G4ParticleDefinition*, G4DecayTable*> originalTables;  /// The replaced Geant4 default tables.
        gtl::flat_hash_map<G4ParticleDefinition*, G4DecayTable*> generatedTables; /// The built generated tables.
    };

private:
    /// @brief State of the given table.
    auto Table(TableType type) -> TableState& { return type == TableType::Light ? fLightTable : fHeavyTable; }
    auto Table(TableType type) const -> const TableState& { return type == TableType::Light ? fLightTable : fHeavyTable; }

    /// @brief Set the enable flag of a table and apply it to the decay tables.
    /// The flag is stored and, when the Geant4 particle table already exists,
    /// the tables are installed or restored immediately.
    auto Enable(TableType type, bool enabled) -> void;
    /// @brief Install the tables of a profile if enabled, restore them otherwise.
    auto InstallIfEnabled(TableType type) -> void;
    /// @brief Build the generated tables of a profile and capture the replaced Geant4 default tables.
    /// The built tables are owned locally and committed to the table state only
    /// after every check has passed, so a fatal error cannot leave a partial
    /// installation.
    auto Build(TableType type) -> void;
    /// @brief Install the built generated tables of a profile.
    auto Install(TableType type) -> void;
    /// @brief Restore the saved Geant4 default tables of a profile.
    auto Restore(TableType type) -> void;
    /// @brief Print the enable/install state, counts and kept states of a profile.
    auto Status(TableType type) const -> void;
    /// @brief Print the effective decay channels of a profile.
    auto Dump(TableType type) const -> void;

    /// @brief Name of a table type, used in the log messages.
    [[nodiscard]] static auto ProfileName(TableType type) -> std::string_view;
    /// @brief Geant4 name of the channel class of a decay channel.
    [[nodiscard]] static auto ChannelTag(const G4VDecayChannel* channel) -> std::string;
    /// @brief Number of channels whose model flag is not `None`.
    template<typename AChannelData, std::size_t N>
    [[nodiscard]] static auto CountModelChannels(const AChannelData (&channels)[N]) -> int;

private:
    TableState fLightTable;
    TableState fHeavyTable;

    PDGHadronDecayMessenger::Register<PDGHadronDecayPhysics> fMessengerRegister;
};

} // namespace Mustard::Geant4X::inline Physics

#include "Mustard/Geant4X/Physics/PDGHadronDecayPhysics.inl"
