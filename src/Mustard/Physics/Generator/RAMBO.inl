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
RAMBO<M, N>::RAMBO(const std::array<int, N>& pdgID, const std::array<double, N>& mass) :
    VersatileEventGenerator<M, N, 4 * N>{pdgID, mass},
    fLogWeightFactor{},
    fWeightUpperBound{} {
    // Logarithmic factorial factors for the massless phase-space weight.
    constexpr auto logPiOverTwo{0.45158270528945486}; // log(pi / 2).
    fLogWeightFactor[1] = logPiOverTwo;
    for (auto k{2}; k < N; ++k) {
        fLogWeightFactor[k] = fLogWeightFactor[k - 1] + logPiOverTwo - std::log(k - 1) - std::log(k);
    }
}

template<int M, int N>
    requires(N >= 2)
auto RAMBO<M, N>::operator()(const RandomState& u, InitialStateMomenta pI) -> Event {
    const auto cmE{this->CalculateCMEnergy(pI)};
    this->CheckCMEnergy(cmE);
    const auto beta{this->BoostToCMFrame(pI)};

    // RAMBO algorithm by R. Kleiss, W. J. Stirling, and S. D. Ellis,
    // "A New Monte Carlo Treatment Of Multiparticle Phase Space At High-Energies",
    // CPC 40 (1986) 359. Based on the MadGraph implementation:
    // Copyright (c) 2009, 2013, the MadTeam. All rights reserved.

    // Generate N massless momenta in infinite phase space.
    std::array<VectorLor, N> p{};
    VectorLor sumP{};
    for (int i{}; i < N; ++i) {
        const auto cosTheta{2 * u[4 * i] - 1};
        const auto sinTheta{std::sqrt(1 - muc::pow(cosTheta, 2))};
        const auto phi{2 * std::numbers::pi * u[4 * i + 1]};
        const auto [sinPhi, cosPhi]{muc::sincos(phi)};
        // Random numbers are in [0, 1); only the zero product needs a guard.
        const auto product{u[4 * i + 2] * u[4 * i + 3]};
        const auto q0{-std::log(product > 0 ? product : muc::default_abs_tol<double>)};
        p[i] = {q0 * sinTheta * sinPhi, q0 * sinTheta * cosPhi, q0 * cosTheta, q0};
        sumP += p[i];
    }

    // Conformal transformation.
    const auto invariantMass{std::sqrt(sumP.m2())};
    const auto conformalBoost{-sumP.vect() / invariantMass};
    const auto gamma{sumP.e() / invariantMass};
    const auto alpha{1 / (1 + gamma)};
    const auto conformalScale{cmE / invariantMass};
    for (auto&& q : p) {
        const auto boostDotP{conformalBoost * q.vect()};
        q = {conformalScale * (gamma * q.e() + boostDotP),
             conformalScale * (q.vect() + conformalBoost * (q.e() + alpha * boostDotP))};
    }

    const auto logCME{std::log(cmE)};
    auto logWeight{LogMasslessWeightFromLogCME(logCME)};
    // Rescale the momenta if any final-state particle is massive.
    if (this->fSumMass != 0) {
        const auto& mass{this->fMass};
        std::array<double, N> massSquared{};
        std::array<double, N> momentumSquared{};
        for (int i{}; i < N; ++i) {
            massSquared[i] = muc::pow(mass[i], 2);
            momentumSquared[i] = muc::pow(p[i].e(), 2);
        }

        // Rescale the momenta so that sum_i sqrt(m_i^2 + x^2 p_i^2) = cmE.
        // For N = 2 the mass scale can sit at the kinematic upper bound; use
        // a strictly wider bracket to avoid a spurious endpoint convergence
        // failure from floating-point roundoff.
        const auto rootUpperBound{[&] {
            if constexpr (N == 2) {
                return 2.;
            } else {
                return std::sqrt(1 - muc::pow(this->fSumMass / cmE, 2));
            }
        }()};
        const auto [massScale, converged]{muc::find_root::brent(
            [&](auto scale) {
                auto residual{-cmE};
                for (int i{}; i < N; ++i) {
                    residual += std::sqrt(massSquared[i] + muc::pow(scale, 2) * momentumSquared[i]);
                }
                return residual;
            },
            0., rootUpperBound)};
        if (not converged) [[unlikely]] {
            PrintWarning("Momentum scale not converged.");
        }

        // Apply the rescaling and calculate the mass-effect weight factor.
        double logBetaProduct{};
        double momentumBetaSum{};
        for (int i{}; i < N; ++i) {
            const auto momentum{massScale * p[i].e()};
            const auto energy{std::sqrt(massSquared[i] + muc::pow(momentum, 2))};
            p[i] = {energy, massScale * p[i].vect()};
            const auto beta{momentum / energy};
            logBetaProduct += std::log(beta);
            momentumBetaSum += momentum * beta;
        }
        logWeight += (2 * N - 3) * std::log(massScale) + logBetaProduct + logCME - std::log(momentumBetaSum);
    }

    Event event{.weight = std::exp(logWeight), .pdgID = this->fPDGID, .p = p};
    this->BoostToLabFrame(beta, event.p);
    return event;
}

template<int M, int N>
    requires(N >= 2)
auto RAMBO<M, N>::WeightUpperBound(double cmE) const -> double {
    this->CheckCMEnergy(cmE);
    if (fWeightUpperBound.cmE > 0 and cmE == fWeightUpperBound.cmE and this->fMass == fWeightUpperBound.mass) {
        return fWeightUpperBound.value;
    }

    // Work in log space to avoid intermediate overflow/underflow of products.
    const auto logCME{std::log(cmE)};
    auto logWeight{LogMasslessWeightFromLogCME(logCME)};
    const auto& mass{this->fMass};
    std::array<double, N> massFraction{};
    auto nMassive{0};
    for (int i{}; i < N; ++i) {
        if (mass[i] != 0) {
            massFraction[nMassive++] = mass[i] / cmE;
        }
    }
    const auto sumMassFraction{this->fSumMass / cmE};
    if (nMassive == 1) {
        const auto oneMassFactor{1 - muc::pow(massFraction[0], 2)};
        logWeight += (2 * N - 3) * std::log(oneMassFactor);
    } else if (nMassive == 2) {
        const auto twoBodyFactor{(1 - muc::pow(massFraction[0] + massFraction[1], 2)) *
                                 (1 - muc::pow(massFraction[0] - massFraction[1], 2))};
        logWeight += (N - 1.5) * std::log(twoBodyFactor);
    } else if (nMassive >= 3) {
        const auto maxMassScale{std::sqrt(1 - muc::pow(sumMassFraction, 2))};
        auto logMassEffect{(2 * N - 5) * std::log(maxMassScale)};
        for (int i{}; i < nMassive; ++i) {
            const auto maxEnergyFraction{std::min(0.5 * (1 + muc::pow(massFraction[i], 2)), 1 - sumMassFraction + massFraction[i])};
            const auto maxBetaSq{std::max(0., 1 - muc::pow(massFraction[i] / maxEnergyFraction, 2))};
            logMassEffect += 0.5 * std::log(maxBetaSq);
        }
        logWeight += logMassEffect;
    }
    constexpr auto safetyFactor{1 + muc::default_rel_tol<double>};
    const auto weightUpperBound{std::exp(logWeight) * safetyFactor};
    fWeightUpperBound.value = weightUpperBound;
    fWeightUpperBound.cmE = cmE;
    fWeightUpperBound.mass = mass;
    return weightUpperBound;
}

template<int M, int N>
    requires(N >= 2)
auto RAMBO<M, N>::WeightUpperBound(const InitialStateMomenta& pI) const -> double {
    return WeightUpperBound(this->CalculateCMEnergy(pI));
}

template<int M, int N>
    requires(N >= 2)
auto RAMBO<M, N>::LogMasslessWeightFromLogCME(double logCME) const -> double {
    return (2 * N - 4) * logCME + fLogWeightFactor[N - 1];
}

} // namespace Mustard::inline Physics::inline Generator
