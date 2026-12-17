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
GENBOD<M, N>::GENBOD(const std::array<int, N>& pdgID, const std::array<double, N>& mass) :
    VersatileEventGenerator<M, N, 3 * N - 4>{pdgID, mass},
    fWeightUpperBound{} {}

template<int M, int N>
    requires(N >= 2)
auto GENBOD<M, N>::operator()(const RandomState& u, InitialStateMomenta pI) -> Event {
    const auto cmE{this->CalculateCMEnergy(pI)};
    this->CheckCMEnergy(cmE);
    const auto beta{this->BoostToCMFrame(pI)};

    auto random{u.cbegin()};
    std::array<double, N - 2> u0; // u0 = 1 - u in (0, 1] (u in [0, 1))
    random = std::ranges::transform(random, random + u0.size(), u0.begin(), [](auto u) { return 1 - u; }).in;
    for (auto i{1}; i < ssize(u0); ++i) { // selection sort is good for small N
        const auto key{u0[i]};
        auto j{i - 1};
        for (; j >= 0 and u0[j] > key; --j) {
            u0[j + 1] = u0[j];
        }
        u0[j + 1] = key;
    }

    std::array<double, N> invMass{this->fMass.front()};
    const auto cmEk{cmE - this->fSumMass};
    auto sumMass{this->fMass.front()};
    for (auto i{1}; i < N - 1; ++i) {
        sumMass += this->fMass[i];
        invMass[i] = u0[i - 1] * cmEk + sumMass;
    }
    invMass.back() = cmE;

    using Mustard::MathConstant::pi;
    constexpr auto denomCoeff{2 * muc::pow(2 * pi, 2 * N + 1) * muc::factorial(N - 2)};
    Event event{.weight = muc::pow(cmEk, N - 2) / (denomCoeff * cmE), .pdgID = this->fPDGID, .p = {}};
    std::array<double, N> pRel;
    for (int i{}; i < N - 1; ++i) {
        constexpr auto relativeMomentum{[](double m12, double m1, double m2) {
            // The Källén product can be slightly negative at a threshold due to roundoff.
            const auto kallen{(m12 - m1 - m2) * (m12 + m1 + m2) * (m12 - m1 + m2) * (m12 + m1 - m2)};
            return std::sqrt(std::max(0., kallen)) / (2 * m12);
        }};
        pRel[i] = relativeMomentum(invMass[i + 1], invMass[i], this->fMass[i + 1]);
        event.weight *= pRel[i];
    }

    // clang-format off
    event.p[0] = {muc::hypot(pRel[0], this->fMass[0]), {0, pRel[0], 0}};          // clang-format on
    for (int i{1};; ++i) { // clang-format off
        event.p[i] = {muc::hypot(pRel[i - 1], this->fMass[i]), {0, -pRel[i - 1], 0}}; // clang-format on

        const auto cZ{2 * (*random++) - 1};
        const auto sZ{std::sqrt(1 - muc::pow(cZ, 2))};
        const auto phiY{CLHEP::twopi * (*random++)};
        const auto [sY, cY]{muc::sincos(phiY)};
        for (int j{}; j <= i; ++j) {
            auto& p{event.p[j]};
            auto x{p.x()};
            const auto y{p.y()};
            p.setPx(cZ * x - sZ * y);
            p.setPy(sZ * x + cZ * y); // rotation around Z
            x = p.x();
            const auto z{p.z()};
            p.setPx(cY * x - sY * z);
            p.setPz(sY * x + cY * z); // rotation around Y
        }

        if (i == N - 1) {
            break;
        }

        const auto beta{pRel[i] / muc::hypot(pRel[i], invMass[i])};
        for (int j{}; j <= i; ++j) {
            event.p[j].boost(0, beta, 0);
        }
    }

    // Ensure the random state is exactly exhausted
    assert(random == u.cend());

    this->BoostToLabFrame(beta, event.p);
    return event;
}

template<int M, int N>
    requires(N >= 2)
auto GENBOD<M, N>::WeightUpperBound(double cmE) const -> double {
    this->CheckCMEnergy(cmE);
    if (fWeightUpperBound.cmE > 0 and
        cmE == fWeightUpperBound.cmE and this->fMass == fWeightUpperBound.mass) {
        return fWeightUpperBound.value;
    }

    const auto delta{cmE - this->fSumMass};
    const auto& mass{this->fMass};
    std::array<double, N> cumulativeMass{};
    cumulativeMass[0] = mass[0];
    for (int i{1}; i < N; ++i) {
        cumulativeMass[i] = cumulativeMass[i - 1] + mass[i];
    }
    // Work in log space to avoid intermediate overflow/underflow of products.
    double logProduct{};
    for (int i{}; i < N - 1; ++i) {
        const auto parent{cumulativeMass[i + 1] + delta};
        const auto log1{std::log(delta)};
        const auto log2{std::log(2 * cumulativeMass[i + 1] + delta)};
        const auto log3{std::log(delta + 2 * mass[i + 1])};
        const auto log4{std::log(2 * cumulativeMass[i] + delta)};
        logProduct += 0.5 * (log1 + log2 + log3 + log4) - std::log(2 * parent);
    }

    using Mustard::MathConstant::pi;
    constexpr auto denomCoeff{2 * muc::pow(2 * pi, 2 * N + 1) * muc::factorial(N - 2)};
    const auto logWeight{(N - 2) * std::log(delta) - std::log(denomCoeff) - std::log(cmE) + logProduct};
    constexpr auto safetyFactor{1 + muc::default_rel_tol<double>};
    const auto weightUpperBound{std::exp(logWeight) * safetyFactor};
    fWeightUpperBound.value = weightUpperBound;
    fWeightUpperBound.cmE = cmE;
    fWeightUpperBound.mass = mass;
    return weightUpperBound;
}

template<int M, int N>
    requires(N >= 2)
auto GENBOD<M, N>::WeightUpperBound(const InitialStateMomenta& pI) const -> double {
    return WeightUpperBound(this->CalculateCMEnergy(pI));
}

} // namespace Mustard::inline Physics::inline Generator
