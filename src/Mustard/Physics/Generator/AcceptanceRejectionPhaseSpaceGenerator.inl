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

namespace Mustard::inline Physics::inline Generator {

template<int M, int N>
    requires(N >= 2)
AcceptanceRejectionPhaseSpaceGenerator<M, N>::AcceptanceRejectionPhaseSpaceGenerator(const std::array<int, N>& pdgID, const std::array<double, N>& mass) :
    Base{},
    fGENBOD{pdgID, mass},
    fRAMBO{pdgID, mass},
    fNearThresholdKineticFractionThreshold{0.2} {}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::PDGID(const std::array<int, N>& pdgID) -> void {
    fGENBOD.PDGID(pdgID);
    fRAMBO.PDGID(pdgID);
}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::PDGID(int i, int pdgID) -> void {
    fGENBOD.PDGID(i, pdgID);
    fRAMBO.PDGID(i, pdgID);
}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::Mass(const std::array<double, N>& mass) -> void {
    fGENBOD.Mass(mass);
    fRAMBO.Mass(mass);
}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::Mass(int i, double mass) -> void {
    fGENBOD.Mass(i, mass);
    fRAMBO.Mass(i, mass);
}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::NearThresholdKineticFractionThreshold(double threshold) -> void {
    if (not std::isfinite(threshold) or threshold < 0 or threshold > 1) {
        PrintError(fmt::format("Near-threshold kinetic fraction threshold must be in [0, 1] (got {}), not setting it.", threshold));
        return;
    }
    fNearThresholdKineticFractionThreshold = threshold;
}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event {
    if constexpr (N == 2) {
        // GENBOD has a constant weight for N = 2, so no rejection is needed.
        auto event{fGENBOD(rng, pI)};
        event.weight = 1;
        return event;
    } else {
        const auto generateUnitWeight{[&](auto& generator) {
            AcceptanceRejectionGenerator unweighted{generator};
            return unweighted(rng, pI);
        }};
        if constexpr (N >= 5) {
            return generateUnitWeight(fRAMBO);
        } else {
            const auto cmE{this->CalculateCMEnergy(pI)};
            const auto kineticFraction{(cmE - fGENBOD.SumMass()) / cmE};
            if (kineticFraction < fNearThresholdKineticFractionThreshold) {
                return generateUnitWeight(fGENBOD);
            }
            return generateUnitWeight(fRAMBO);
        }
    }
}

} // namespace Mustard::inline Physics::inline Generator
