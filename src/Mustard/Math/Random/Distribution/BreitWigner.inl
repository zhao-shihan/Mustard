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

namespace Mustard::inline Math::Random::inline Distribution {

namespace impl {

template<std::floating_point T, template<typename> typename ABreitWigner>
constexpr BasicBreitWignerParameter<T, ABreitWigner>::BasicBreitWignerParameter() :
    BasicBreitWignerParameter{0, 1} {}

template<std::floating_point T, template<typename> typename ABreitWigner>
constexpr BasicBreitWignerParameter<T, ABreitWigner>::BasicBreitWignerParameter(T mu, T gamma) :
    Base{},
    fMu{mu},
    fGamma{gamma},
    fInfimum{-std::numeric_limits<T>::infinity()},
    fSupremum{std::numeric_limits<T>::infinity()},
    fTruncated{false} {}

template<std::floating_point T, template<typename> typename ABreitWigner>
constexpr BasicBreitWignerParameter<T, ABreitWigner>::BasicBreitWignerParameter(T mu, T gamma, T infimum, T supremum) :
    Base{},
    fMu{mu},
    fGamma{gamma},
    fInfimum{infimum},
    fSupremum{supremum},
    fTruncated{true} {}

template<std::floating_point T, template<typename> typename ABreitWigner>
constexpr auto BasicBreitWignerParameter<T, ABreitWigner>::Truncation(T infimum, T supremum) -> void {
    fInfimum = infimum;
    fSupremum = supremum;
    fTruncated = true;
}

template<std::floating_point T, template<typename> typename ABreitWigner>
constexpr auto BasicBreitWignerParameter<T, ABreitWigner>::RemoveTruncation() -> void {
    fInfimum = -std::numeric_limits<T>::infinity();
    fSupremum = std::numeric_limits<T>::infinity();
    fTruncated = false;
}

template<std::floating_point T, template<typename> typename ABreitWigner>
template<muc::character AChar>
auto BasicBreitWignerParameter<T, ABreitWigner>::StreamOutput(std::basic_ostream<AChar>& os) const -> decltype(os) {
    const auto oldPrecision{os.precision(std::numeric_limits<T>::max_digits10)};
    os << fMu << ' ' << fGamma << ' ' << (fTruncated ? 1 : 0);
    if (fTruncated) {
        os << ' ' << fInfimum << ' ' << fSupremum;
    }
    return os << std::setprecision(oldPrecision);
}

template<std::floating_point T, template<typename> typename ABreitWigner>
template<muc::character AChar>
auto BasicBreitWignerParameter<T, ABreitWigner>::StreamInput(std::basic_istream<AChar>& is) & -> decltype(is) {
    T mu{};
    T gamma{};
    int truncated{};
    if (not(is >> mu >> gamma >> truncated) or (truncated != 0 and truncated != 1)) {
        is.setstate(std::ios_base::failbit);
        return is;
    }
    if (truncated == 1) {
        T infimum{};
        T supremum{};
        if (not(is >> infimum >> supremum)) {
            return is;
        }
        fMu = mu;
        fGamma = gamma;
        fInfimum = infimum;
        fSupremum = supremum;
        fTruncated = true;
    } else {
        fMu = mu;
        fGamma = gamma;
        fInfimum = -std::numeric_limits<T>::infinity();
        fSupremum = std::numeric_limits<T>::infinity();
        fTruncated = false;
    }
    return is;
}

template<template<typename> typename ADerived, std::floating_point T>
constexpr BreitWignerBase<ADerived, T>::BreitWignerBase(T mu, T gamma) :
    Base{},
    fParameter{mu, gamma} {}

template<template<typename> typename ADerived, std::floating_point T>
constexpr BreitWignerBase<ADerived, T>::BreitWignerBase(T mu, T gamma, T infimum, T supremum) :
    Base{},
    fParameter{mu, gamma, infimum, supremum} {}

template<template<typename> typename ADerived, std::floating_point T>
constexpr BreitWignerBase<ADerived, T>::BreitWignerBase(const typename Base::ParameterType& p) :
    Base{},
    fParameter{p} {}

} // namespace impl

template<std::floating_point T>
constexpr auto BreitWigner<T>::Impl(auto& g, const BreitWignerParameter<T>& p) -> T {
    constexpr auto eps{muc::default_abs_tol<T>}; // clang-format off
    const auto u{Uniform<T>{eps, T{1} - eps}(g)}; // clang-format on
    if (not p.Truncated()) {
        return p.Mu() + p.Gamma() * std::tan(std::numbers::pi_v<T> * (u - T{0.5}));
    }
    const T lowerAngle{std::atan((p.Infimum() - p.Mu()) / p.Gamma())};
    const T upperAngle{std::atan((p.Supremum() - p.Mu()) / p.Gamma())};
    return p.Mu() + p.Gamma() * std::tan(lowerAngle + u * (upperAngle - lowerAngle));
}

} // namespace Mustard::inline Math::Random::inline Distribution
