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

#include "Mustard/Env/MonteCarloEnv.h++"
#include "Mustard/Geant4X/DecayChannel/PhaseSpaceDecayChannel.h++"
#include "Mustard/Geant4X/Management/Exception.h++"
#include "Mustard/Geant4X/Physics/HadronDecayData/HadronDecayDataCommon.h++"
#include "Mustard/Math/Random/Distribution/BreitWigner.h++"
#include "Mustard/Math/Vector.h++"
#include "Mustard/Physics/Generator/AcceptanceRejectionPhaseSpaceGenerator.h++"

#include "G4DecayProducts.hh"
#include "G4DynamicParticle.hh"
#include "G4LorentzVector.hh"
#include "G4ParticleDefinition.hh"
#include "G4String.hh"
#include "G4ThreeVector.hh"

#include "muc/numeric"

#include "fmt/format.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <memory>
#include <string_view>

namespace Mustard::Geant4X::inline DecayChannel {

struct PhaseSpaceDecayChannel::SamplingSpec {
    double parentMass;
    std::array<double, fgMaxDaughters> nominalMass;
    std::array<double, fgMaxDaughters> width;
    std::array<double, fgMaxDaughters> minMass;
    std::array<double, fgMaxDaughters> maxMass;
    double sumNominal;
    bool withWidth;
    bool open;
};

PhaseSpaceDecayChannel::PhaseSpaceDecayChannel(std::string_view parentName, double br,
                                               std::span<const std::string_view> daughterNames, int verbose) :
    G4VDecayChannel{"Phase Space", verbose} {
    const int daughterCount{static_cast<int>(std::ssize(daughterNames))};
    if (daughterCount < fgMinDaughters or daughterCount > fgMaxDaughters) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.PhaseSpaceDecayChannel.DaughterCountOutOfRange",
            fmt::format(
                "Expected between {} and {} daughters, got {}.",
                fgMinDaughters, fgMaxDaughters, daughterCount));
        return;
    }
    if (parentName.empty()) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.PhaseSpaceDecayChannel.EmptyParentName",
            "Parent name must not be empty.");
        return;
    }
    SetParent(G4String{parentName});
    SetBR(br);
    SetNumberOfDaughters(daughterCount);
    for (int i{}; i < daughterCount; ++i) {
        if (daughterNames[i].empty()) [[unlikely]] {
            Exception<FatalException>(
                "Mustard.PhaseSpaceDecayChannel.EmptyDaughterName",
                fmt::format(
                    "Parent '{}' has an empty daughter name at index {}.",
                    parentName, i));
            return;
        }
        SetDaughter(i, G4String{daughterNames[i]});
    }
}

PhaseSpaceDecayChannel::PhaseSpaceDecayChannel(std::string_view parentName, double br,
                                               std::initializer_list<std::string_view> daughterNames, int verbose) :
    PhaseSpaceDecayChannel{parentName, br, std::span<const std::string_view>{daughterNames}, verbose} {}

auto PhaseSpaceDecayChannel::IsOKWithParentMass(double parentMass) -> bool {
    return ComputeSamplingSpec(parentMass).open;
}

auto PhaseSpaceDecayChannel::DecayIt(double parentMass) -> G4DecayProducts* {
    const auto spec{ComputeSamplingSpec(parentMass)};
    const auto parent{GetParent()};
    if (parent == nullptr) [[unlikely]] {
        return nullptr;
    }
    const G4DynamicParticle parentParticle{parent, {}, 0, spec.parentMass};
    auto products{std::make_unique<G4DecayProducts>(parentParticle)};
    if (not spec.open) [[unlikely]] {
        Exception<JustWarning>(
            "Mustard.PhaseSpaceDecayChannel.DecayNotOpen",
            fmt::format(
                "Cannot generate a {}-body phase-space decay for parent '{}' at mass {:.17g}.",
                numberOfDaughters, GetParentName(), spec.parentMass));
        return products.release();
    }
    std::array<double, fgMaxDaughters> daughterMasses{};
    if (not SampleDaughterMasses(spec, daughterMasses)) [[unlikely]] {
        Exception<JustWarning>(
            "Mustard.PhaseSpaceDecayChannel.DaughterMassSamplingFailed",
            fmt::format(
                "Cannot sample daughter masses for a {}-body phase-space decay of parent '{}' at mass {:.17g} within {} attempts.",
                numberOfDaughters, GetParentName(), spec.parentMass, fgMaxSamplingAttempts));
        return products.release();
    }
    // No-width endpoint window.  ComputeSamplingSpec makes such a channel open
    // only for parentMass >= sumNominal, so this branch covers the one-sided
    // window [sumNominal, sumNominal + tolerance].  Endpoint products carry
    // nominal masses at rest: their total four-momentum is (sumNominal, 0), so
    // the energy residual parentMass - sumNominal is at most the tolerance and
    // vanishes at parentMass == sumNominal.
    constexpr muc::tolerance<double> endpointTolerance{};
    if (not spec.withWidth and spec.parentMass - spec.sumNominal <= endpointTolerance.at(spec.parentMass, spec.sumNominal)) {
        for (int i{}; i < numberOfDaughters; ++i) {
            auto daughter{std::make_unique<G4DynamicParticle>(GetDaughter(i), G4ThreeVector{}, 0.0, daughterMasses[i])};
            products->PushProducts(daughter.get());
            daughter.release();
        }
        return products.release();
    }
    std::array<VectorLor, fgMaxDaughters> finalMomenta{};
    int missingDaughterIndex{-1};
    const auto generate{[&]<int N>() -> bool {
        std::array<int, N> pdgID{};
        std::array<double, N> masses{};
        for (int i{}; i < N; ++i) {
            const auto daughter{GetDaughter(i)};
            if (daughter == nullptr) [[unlikely]] {
                missingDaughterIndex = i;
                return false;
            }
            pdgID[i] = daughter->GetPDGEncoding();
            masses[i] = daughterMasses[i];
        }
        AcceptanceRejectionPhaseSpaceGenerator<1, N> generator{pdgID, masses};
        const auto event{generator(Env::RandomEngine(), {spec.parentMass, {}})};
        for (int i{}; i < N; ++i) {
            finalMomenta[i] = event.p[i];
        }
        return true;
    }};
    bool generated{};
    static_assert(fgMaxDaughters == 12, "Update the daughter-count switch in DecayIt when changing fgMaxDaughters.");
    switch (numberOfDaughters) {
    case 2:
        generated = generate.template operator()<2>();
        break;
    case 3:
        generated = generate.template operator()<3>();
        break;
    case 4:
        generated = generate.template operator()<4>();
        break;
    case 5:
        generated = generate.template operator()<5>();
        break;
    case 6:
        generated = generate.template operator()<6>();
        break;
    case 7:
        generated = generate.template operator()<7>();
        break;
    case 8:
        generated = generate.template operator()<8>();
        break;
    case 9:
        generated = generate.template operator()<9>();
        break;
    case 10:
        generated = generate.template operator()<10>();
        break;
    case 11:
        generated = generate.template operator()<11>();
        break;
    case 12:
        generated = generate.template operator()<12>();
        break;
    default:
        break;
    }
    if (not generated) [[unlikely]] {
        if (missingDaughterIndex >= 0) {
            Exception<JustWarning>(
                "Mustard.PhaseSpaceDecayChannel.DaughterNotResolved",
                fmt::format(
                    "Cannot resolve daughter at index {} of a {}-body decay of parent '{}'.",
                    missingDaughterIndex, numberOfDaughters, GetParentName()));
        } else {
            Exception<JustWarning>(
                "Mustard.PhaseSpaceDecayChannel.DecayGenerationFailed",
                fmt::format(
                    "Cannot generate a {}-body decay of parent '{}'.",
                    numberOfDaughters, GetParentName()));
        }
        return products.release();
    }
    for (int i{}; i < numberOfDaughters; ++i) {
        auto daughter{std::make_unique<G4DynamicParticle>(GetDaughter(i), finalMomenta[i])};
        products->PushProducts(daughter.get());
        daughter.release();
    }
    return products.release();
}

auto PhaseSpaceDecayChannel::ComputeSamplingSpec(double parentMass) -> SamplingSpec {
    SamplingSpec spec{};
    if (GetParent() == nullptr) [[unlikely]] {
        return spec;
    }
    if (numberOfDaughters < fgMinDaughters or numberOfDaughters > fgMaxDaughters) [[unlikely]] {
        return spec;
    }
    spec.parentMass = parentMass < 0 ? GetParentMass() : parentMass;
    if (not std::isfinite(spec.parentMass)) [[unlikely]] {
        return spec;
    }
    double sumWidthSquared{};
    for (int i{}; i < numberOfDaughters; ++i) {
        const auto daughter{GetDaughter(i)};
        if (daughter == nullptr) [[unlikely]] {
            return spec;
        }
        spec.nominalMass[i] = daughter->GetPDGMass();
        spec.width[i] = daughter->GetPDGWidth();
        spec.sumNominal += spec.nominalMass[i];
        sumWidthSquared += spec.width[i] * spec.width[i];
        spec.withWidth = spec.withWidth or spec.width[i] > HadronDecayDataCommon::DynamicMassRelativeWidthThreshold() * spec.nominalMass[i];
    }
    const auto rangeMass{GetRangeMass()};
    if (not std::isfinite(rangeMass) or rangeMass < 0) [[unlikely]] {
        Exception<FatalException>(
            "Mustard.PhaseSpaceDecayChannel.InvalidRangeMass",
            fmt::format(
                "Invalid decay range mass {} for parent '{}'.",
                rangeMass, GetParentName()));
        return spec;
    }
    if (not spec.withWidth or sumWidthSquared <= 0 or rangeMass == 0) {
        // rangeMass == 0 is Geant4's zero-width limit; nominal daughter masses are used.
        for (int i{}; i < numberOfDaughters; ++i) {
            spec.minMass[i] = spec.nominalMass[i];
            spec.maxMass[i] = spec.nominalMass[i];
        }
        spec.withWidth = false;
        spec.open = spec.parentMass >= spec.sumNominal;
        return spec;
    }
    const auto maxDeviation{(spec.parentMass - spec.sumNominal) / std::sqrt(sumWidthSquared)};
    if (maxDeviation <= -rangeMass) {
        return spec;
    }
    const auto upperDeviation{std::min(maxDeviation, rangeMass)};
    double minSum{};
    auto rangesValid{true};
    for (int i{}; i < numberOfDaughters; ++i) {
        if (spec.width[i] > 0) {
            spec.minMass[i] = std::max(0.0, spec.nominalMass[i] - rangeMass * spec.width[i]);
            spec.maxMass[i] = spec.nominalMass[i] + upperDeviation * spec.width[i];
            rangesValid = rangesValid and std::isfinite(spec.minMass[i]) and std::isfinite(spec.maxMass[i]) and
                          spec.maxMass[i] >= spec.minMass[i] and spec.maxMass[i] >= 0;
        } else {
            spec.minMass[i] = spec.nominalMass[i];
            spec.maxMass[i] = spec.nominalMass[i];
        }
        minSum += spec.minMass[i];
    }
    spec.open = rangesValid and minSum < spec.parentMass;
    return spec;
}

auto PhaseSpaceDecayChannel::SampleDaughterMasses(const SamplingSpec& spec, std::span<double> masses) const -> bool {
    if (not spec.withWidth) {
        std::copy_n(spec.nominalMass.begin(), numberOfDaughters, masses.begin());
        return true;
    }
    auto& rng{Env::RandomEngine()};
    for (int attempt{}; attempt < fgMaxSamplingAttempts; ++attempt) {
        double sumMass{};
        bool valid{true};
        for (int i{}; i < numberOfDaughters; ++i) {
            if (spec.width[i] > 0) {
                if (spec.maxMass[i] <= spec.minMass[i]) {
                    masses[i] = spec.minMass[i];
                } else {
                    Random::BreitWigner<double> distribution{
                        spec.nominalMass[i], spec.width[i], spec.minMass[i], spec.maxMass[i]};
                    masses[i] = distribution(rng);
                }
            } else {
                masses[i] = spec.nominalMass[i];
            }
            valid = valid and std::isfinite(masses[i]) and masses[i] >= 0;
            sumMass += masses[i];
        }
        if (valid and sumMass < spec.parentMass) {
            return true;
        }
    }
    return false;
}

} // namespace Mustard::Geant4X::inline DecayChannel
