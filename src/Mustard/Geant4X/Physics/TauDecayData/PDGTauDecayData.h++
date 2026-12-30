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

#include <array>
#include <cstdint>
#include <iterator>
#include <span>
#include <string_view>

namespace Mustard::Geant4X::inline Physics::inline TauDecayData {

/// @brief PDG 2026 tau- decay channels for Geant4, normalized to unit total.
class PDGTauDecayData {
public:
    /// @brief Geant4 decay channel class used to build a tau channel.
    enum struct ChannelClass : std::int_least8_t {
        PhaseSpace,  ///< Mustard::Geant4X::PhaseSpaceDecayChannel.
        TauLeptonic, ///< G4TauLeptonicDecayChannel.
    };

    /// @brief One tau- decay channel reconstructed from PDG 2026.
    struct ChannelData {
        ChannelClass channelClass;                    ///< Geant4 decay channel class.
        int daughterCount;                            ///< Number of valid daughterName entries.
        std::array<std::string_view, 7> daughterName; ///< G4 daughter names in decay-product order; unused entries are empty.
        double branchingRatio;                        ///< Normalized branching fraction.
    };

public:
    /// @brief Returns all tau- channels in G4DecayTable insertion order.
    static constexpr auto ChannelTable() -> auto { return std::span{fgChannelData}; }
    /// @brief Returns the number of tau- channels.
    static constexpr auto ChannelCount() -> auto { return static_cast<int>(std::ssize(fgChannelData)); }

private:
    static constexpr ChannelData fgChannelData[]{
        {ChannelClass::PhaseSpace,  3, {"pi-", "pi0", "nu_tau", {}, {}, {}, {}},               0.2549309362967645    },
        {ChannelClass::TauLeptonic, 3, {"e-", "anti_nu_e", "nu_tau", {}, {}, {}, {}},          0.17846772920775386   },
        {ChannelClass::TauLeptonic, 3, {"mu-", "anti_nu_mu", "nu_tau", {}, {}, {}, {}},        0.1736568962021536    },
        {ChannelClass::PhaseSpace,  2, {"pi-", "nu_tau", {}, {}, {}, {}, {}},                  0.10815125412589863   },
        {ChannelClass::PhaseSpace,  4, {"pi-", "pi0", "pi0", "nu_tau", {}, {}, {}},            0.09258992910778373   },
        {ChannelClass::PhaseSpace,  4, {"pi-", "pi+", "pi-", "nu_tau", {}, {}, {}},            0.08986007010460591   },
        {ChannelClass::PhaseSpace,  5, {"pi-", "pi+", "pi-", "pi0", "nu_tau", {}, {}},         0.02740452803190155   },
        {ChannelClass::PhaseSpace,  3, {"pi-", "omega", "nu_tau", {}, {}, {}, {}},             0.01949423002269319   },
        {ChannelClass::PhaseSpace,  5, {"pi-", "pi0", "pi0", "pi0", "nu_tau", {}, {}},         0.01043515501214754   },
        {ChannelClass::PhaseSpace,  3, {"pi-", "anti_kaon0", "nu_tau", {}, {}, {}, {}},        0.00838398700975978   },
        {ChannelClass::PhaseSpace,  2, {"kaon-", "nu_tau", {}, {}, {}, {}, {}},                0.006965392008108397  },
        {ChannelClass::PhaseSpace,  3, {"kaon-", "pi0", "nu_tau", {}, {}, {}, {}},             0.004328066005038292  },
        {ChannelClass::PhaseSpace,  4, {"pi-", "omega", "pi0", "nu_tau", {}, {}, {}},          0.004085346004755742  },
        {ChannelClass::PhaseSpace,  4, {"pi-", "anti_kaon0", "pi0", "nu_tau", {}, {}, {}},     0.003817031004443397  },
        {ChannelClass::PhaseSpace,  4, {"kaon-", "pi+", "pi-", "nu_tau", {}, {}, {}},          0.002927159003407499  },
        {ChannelClass::PhaseSpace,  4, {"kaon-", "kaon0", "pi0", "nu_tau", {}, {}, {}},        0.0014999670017461083 },
        {ChannelClass::PhaseSpace,  3, {"kaon-", "kaon0", "nu_tau", {}, {}, {}, {}},           0.001485731001729536  },
        {ChannelClass::PhaseSpace,  4, {"kaon-", "kaon+", "pi-", "nu_tau", {}, {}, {}},        0.0014349290016703975 },
        {ChannelClass::PhaseSpace,  4, {"eta", "pi-", "pi0", "nu_tau", {}, {}, {}},            0.0013885860016164498 },
        {ChannelClass::PhaseSpace,  6, {"pi-", "pi0", "pi0", "pi0", "pi0", "nu_tau", {}},      0.0011210980013050677 },
        {ChannelClass::PhaseSpace,  4, {"pi-", "kaon0S", "kaon0L", "nu_tau", {}, {}, {}},      0.001080113001257357  },
        {ChannelClass::PhaseSpace,  6, {"pi-", "pi-", "pi+", "pi0", "pi0", "nu_tau", {}},      0.0009796897239404544 },
        {ChannelClass::PhaseSpace,  6, {"pi-", "pi-", "pi-", "pi+", "pi+", "nu_tau", {}},      0.0008271220009628508 },
        {ChannelClass::PhaseSpace,  4, {"kaon-", "pi0", "pi0", "nu_tau", {}, {}, {}},          0.0006473540007535833 },
        {ChannelClass::PhaseSpace,  5, {"kaon-", "pi0", "pi0", "pi0", "nu_tau", {}, {}},       0.0004774839076558379 },
        {ChannelClass::PhaseSpace,  3, {"kaon-", "omega", "nu_tau", {}, {}, {}, {}},           0.0004100487222773368 },
        {ChannelClass::PhaseSpace,  3, {"pi-", "gamma", "nu_tau", {}, {}, {}, {}},             0.0003969711528621132 },
        {ChannelClass::PhaseSpace,  5, {"kaon-", "pi+", "pi-", "pi0", "nu_tau", {}, {}},       0.00039364903275824597},
        {ChannelClass::PhaseSpace,  5, {"pi-", "kaon0S", "kaon0L", "pi0", "nu_tau", {}, {}},   0.00032466551817794236},
        {ChannelClass::PhaseSpace,  5, {"pi-", "anti_kaon0", "pi0", "pi0", "nu_tau", {}, {}},  0.00026302062390618175},
        {ChannelClass::PhaseSpace,  5, {"anti_kaon0", "pi-", "pi-", "pi+", "nu_tau", {}, {}},  0.00024696991658749713},
        {ChannelClass::PhaseSpace,  4, {"pi-", "kaon0S", "kaon0S", "nu_tau", {}, {}, {}},      0.0002349068393734545 },
        {ChannelClass::PhaseSpace,  4, {"pi-", "kaon0L", "kaon0L", "nu_tau", {}, {}, {}},      0.0002349068393734545 },
        {ChannelClass::PhaseSpace,  5, {"eta", "pi-", "pi+", "pi-", "nu_tau", {}, {}},         0.0002204090002565776 },
        {ChannelClass::PhaseSpace,  5, {"eta", "pi-", "pi0", "pi0", "nu_tau", {}, {}},         0.00019447357982638625},
        {ChannelClass::PhaseSpace,  3, {"eta", "kaon-", "nu_tau", {}, {}, {}, {}},             0.0001547394975801319 },
        {ChannelClass::PhaseSpace,  4, {"eta", "anti_kaon0", "pi-", "nu_tau", {}, {}, {}},     9.384039747923939e-05 },
        {ChannelClass::PhaseSpace,  5, {"pi-", "pi-", "pi+", "omega", "nu_tau", {}, {}},       8.426172025808889e-05 },
        {ChannelClass::PhaseSpace,  5, {"pi-", "omega", "pi0", "pi0", "nu_tau", {}, {}},       7.178887669356926e-05 },
        {ChannelClass::PhaseSpace,  5, {"kaon-", "kaon+", "pi-", "pi0", "nu_tau", {}, {}},     6.081260070079181e-05 },
        {ChannelClass::PhaseSpace,  4, {"eta", "kaon-", "pi0", "nu_tau", {}, {}, {}},          4.8331372336262444e-05},
        {ChannelClass::PhaseSpace,  7, {"pi-", "pi-", "pi-", "pi+", "pi+", "pi0", "nu_tau"},   3.7743177623936746e-05},
        {ChannelClass::PhaseSpace,  3, {"phi", "kaon-", "nu_tau", {}, {}, {}, {}},             3.674001497366897e-05 },
        {ChannelClass::PhaseSpace,  5, {"pi-", "kaon0S", "kaon0S", "pi0", "nu_tau", {}, {}},   1.8210469001198765e-05},
        {ChannelClass::PhaseSpace,  5, {"pi-", "kaon0L", "kaon0L", "pi0", "nu_tau", {}, {}},   1.8210469001198765e-05},
        {ChannelClass::PhaseSpace,  7, {"pi-", "pi-", "pi+", "pi0", "pi0", "pi0", "nu_tau"},   1.381755058608498e-05 },
        {ChannelClass::PhaseSpace,  7, {"kaon-", "pi-", "pi-", "pi+", "pi+", "pi0", "nu_tau"}, 1.1069811842886342e-06},
        {ChannelClass::PhaseSpace,  6, {"kaon-", "pi-", "pi-", "pi+", "pi+", "nu_tau", {}},    5.928573291901438e-07 },
    };
};

} // namespace Mustard::Geant4X::inline Physics::inline TauDecayData
