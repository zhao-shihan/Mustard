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

#include "Mustard/Math/Random/Distribution/Uniform.h++"
#include "Mustard/Math/Random/RandomNumberDistributionBase.h++"
#include "Mustard/Utility/ClassSemanticHelper.h++"

#include "CLHEP/Random/RandomEngine.h"

#include "TRandom.h"

#include "muc/concepts"
#include "muc/numeric"

#include <cmath>
#include <concepts>
#include <iomanip>
#include <ios>
#include <limits>
#include <numbers>
#include <random>
#include <type_traits>

namespace Mustard::inline Math::Random::inline Distribution {

namespace impl {

template<std::floating_point T, template<typename> typename ABreitWigner>
class BasicBreitWignerParameter final : public DistributionParameterBase<BasicBreitWignerParameter<T, ABreitWigner>,
                                                                         ABreitWigner<T>> {
private:
    using Base = DistributionParameterBase<BasicBreitWignerParameter<T, ABreitWigner>,
                                           ABreitWigner<T>>;

public:
    constexpr BasicBreitWignerParameter();
    constexpr BasicBreitWignerParameter(T mu, T gamma);
    constexpr BasicBreitWignerParameter(T mu, T gamma, T infimum, T supremum);

    constexpr auto Mu() const -> auto { return fMu; }
    constexpr auto Gamma() const -> auto { return fGamma; }
    constexpr auto Infimum() const -> auto { return fInfimum; }
    constexpr auto Supremum() const -> auto { return fSupremum; }
    constexpr auto Truncated() const -> auto { return fTruncated; }

    constexpr auto Mu(T mu) -> void { fMu = mu; }
    constexpr auto Gamma(T gamma) -> void { fGamma = gamma; }
    constexpr auto Truncation(T infimum, T supremum) -> void;
    constexpr auto RemoveTruncation() -> void;

    template<muc::character AChar>
    friend auto operator<<(std::basic_ostream<AChar>& os, const BasicBreitWignerParameter& self) -> decltype(os) { return self.StreamOutput(os); }
    template<muc::character AChar>
    friend auto operator>>(std::basic_istream<AChar>& is, BasicBreitWignerParameter& self) -> decltype(is) { return self.StreamInput(is); }

private:
    template<muc::character AChar>
    auto StreamOutput(std::basic_ostream<AChar>& os) const -> decltype(os);
    template<muc::character AChar>
    auto StreamInput(std::basic_istream<AChar>& is) & -> decltype(is);

private:
    T fMu;
    T fGamma;
    T fInfimum;
    T fSupremum;
    bool fTruncated;
};

template<template<typename> typename ADerived, std::floating_point T>
class BreitWignerBase : public RandomNumberDistributionBase<ADerived<T>,
                                                            BasicBreitWignerParameter<T, ADerived>,
                                                            T> {
private:
    using Base = RandomNumberDistributionBase<ADerived<T>,
                                              BasicBreitWignerParameter<T, ADerived>,
                                              T>;

public:
    constexpr BreitWignerBase() = default;
    constexpr BreitWignerBase(T mu, T gamma);
    constexpr BreitWignerBase(T mu, T gamma, T infimum, T supremum);
    constexpr explicit BreitWignerBase(const typename Base::ParameterType& p);

protected:
    MUSTARD_UTILITY_DECLARE_NONVIRTUAL_PROTECTED_DEFAULT_DESTRUCTOR_IN_DEFAULT_MOVEABLE(BreitWignerBase)

public:
    constexpr auto Reset() -> void {}

    constexpr auto Parameter() const -> auto { return fParameter; }
    constexpr auto Mu() const -> auto { return fParameter.Mu(); }
    constexpr auto Gamma() const -> auto { return fParameter.Gamma(); }
    constexpr auto Infimum() const -> auto { return fParameter.Infimum(); }
    constexpr auto Supremum() const -> auto { return fParameter.Supremum(); }
    constexpr auto Truncated() const -> auto { return fParameter.Truncated(); }

    constexpr auto Parameter(const typename Base::ParameterType& p) -> void { fParameter = p; }
    constexpr auto Mu(T mu) -> void { fParameter.Mu(mu); }
    constexpr auto Gamma(T gamma) -> void { fParameter.Gamma(gamma); }
    constexpr auto Truncation(T infimum, T supremum) -> void { fParameter.Truncation(infimum, supremum); }
    constexpr auto RemoveTruncation() -> void { fParameter.RemoveTruncation(); }

    template<muc::character AChar>
    friend auto operator<<(std::basic_ostream<AChar>& os, const BreitWignerBase& self) -> auto& { return os << self.fParameter; }
    template<muc::character AChar>
    friend auto operator>>(std::basic_istream<AChar>& is, BreitWignerBase& self) -> auto& { return is >> self.fParameter; }

protected:
    typename Base::ParameterType fParameter;
};

} // namespace impl

/// @brief Generates random floating-point values from a non-relativistic
///        Breit-Wigner (Cauchy) distribution.
///
/// The density is
/// @f[
/// f(x) = \frac{1}{\pi\gamma\left(1 + \left(\frac{x-\mu}{\gamma}\right)^2\right)}.
/// @f]
/// The distribution is untruncated by default.  A finite truncation interval
/// can be requested explicitly by constructing it with `(mu, gamma, infimum, supremum)`
/// or calling `Truncation(infimum, supremum)`.
///
/// Sampling uses the inverse CDF directly; both the untruncated and truncated
/// cases are O(1) with no rejection loop.
///
/// @pre `gamma` is positive; when truncation is enabled, the bounds are ordered.
///      These preconditions are not validated at runtime; callers must satisfy them.
/// @tparam T The result type.
template<std::floating_point T = double>
class BreitWigner;

/// @brief Parameter type for the Breit-Wigner distribution.
template<std::floating_point T>
using BreitWignerParameter = impl::BasicBreitWignerParameter<T, BreitWigner>;

template<std::floating_point T>
class BreitWigner final : public impl::BreitWignerBase<BreitWigner, T> {
public:
    using impl::BreitWignerBase<BreitWigner, T>::BreitWignerBase;

    template<std::uniform_random_bit_generator G>
    constexpr auto operator()(G& g) -> auto { return Impl(g, this->fParameter); }
    template<std::uniform_random_bit_generator G>
    constexpr auto operator()(G& g, const BreitWignerParameter<T>& p) -> auto { return Impl(g, p); }

    auto operator()(CLHEP::HepRandomEngine& g) -> auto { return Impl(g, this->fParameter); }
    auto operator()(CLHEP::HepRandomEngine& g, const BreitWignerParameter<T>& p) -> auto { return Impl(g, p); }

    auto operator()(TRandom& g) -> auto { return Impl(g, this->fParameter); }
    auto operator()(TRandom& g, const BreitWignerParameter<T>& p) -> auto { return Impl(g, p); }

    constexpr auto Min() const -> auto { return this->fParameter.Infimum(); }
    constexpr auto Max() const -> auto { return this->fParameter.Supremum(); }

private:
    static constexpr auto Impl(auto& g, const BreitWignerParameter<T>& p) -> T;
};

template<typename T, typename U>
BreitWigner(T, U) -> BreitWigner<std::common_type_t<T, U>>;

template<typename T, typename U, typename V, typename W>
BreitWigner(T, U, V, W) -> BreitWigner<std::common_type_t<T, U, V, W>>;

} // namespace Mustard::inline Math::Random::inline Distribution

#include "Mustard/Math/Random/Distribution/BreitWigner.inl"
