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
    fRAMBO{pdgID, mass} {}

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
        const auto cmE{this->CalculateCMEnergy(pI)};
        const auto excessEnergyFraction{(cmE - fGENBOD.SumMass()) / cmE};
        if (excessEnergyFraction < ExcessEnergyFractionThreshold()) {
            return generateUnitWeight(fGENBOD);
        }
        return generateUnitWeight(fRAMBO);
    }
}

template<int M, int N>
    requires(N >= 2)
auto AcceptanceRejectionPhaseSpaceGenerator<M, N>::ExcessEnergyFractionThreshold() const -> double {
    // Empirical values from timing benchmarks of GENBOD and RAMBO
    // acceptance-rejection generation over representative multiplicity and mass
    // configurations. They affect sampling efficiency only.
    constexpr auto thresholdCoefficient{4.5};
    constexpr auto thresholdExponent{1.8};
    constexpr auto massRatioThreshold{10.0};
    constexpr auto fourBodyThreshold{0.01};

    if constexpr (N == 4) {
        int nMassive{};
        int nMassless{};
        double minMass{};
        double maxMass{};
        for (auto&& mass : std::as_const(fGENBOD.Mass())) {
            if (mass > 0) {
                if (nMassive == 0 or mass < minMass) {
                    minMass = mass;
                }
                if (mass > maxMass) {
                    maxMass = mass;
                }
                ++nMassive;
            } else if (mass == 0) {
                ++nMassless;
            }
        }
        if (nMassive == 2 and nMassless == 2 and maxMass > massRatioThreshold * minMass) {
            return fourBodyThreshold;
        }
    }

    return thresholdCoefficient * std::pow(N, -thresholdExponent);
}

} // namespace Mustard::inline Physics::inline Generator
