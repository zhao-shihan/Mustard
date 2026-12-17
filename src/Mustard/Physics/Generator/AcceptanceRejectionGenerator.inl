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

template<impl::WeightUpperBoundedGenerator AGenerator>
AcceptanceRejectionGenerator<AGenerator>::AcceptanceRejectionGenerator(AGenerator& generator) :
    Base{},
    fGenerator{generator} {}

template<impl::WeightUpperBoundedGenerator AGenerator>
auto AcceptanceRejectionGenerator<AGenerator>::operator()(muc::rng_ref rng, InitialStateMomenta pI) -> Event {
    const auto weightUpperBound{fGenerator.WeightUpperBound(pI)};
    if (not std::isfinite(weightUpperBound) or weightUpperBound <= 0) {
        Throw<std::runtime_error>(fmt::format("Invalid weight upper bound for acceptance-rejection sampling: {}", weightUpperBound));
    }
    Random::Uniform<double> weightUniform{0, weightUpperBound};
    constexpr auto maxAttempts{1'000'000};
    Event event{};
    for (int attempt{}; attempt < maxAttempts; ++attempt) {
        event = fGenerator(rng, pI);
        if (weightUniform(rng) < event.weight) {
            event.weight = 1;
            return event;
        }
    }
    PrintWarning(fmt::format(
        "No event accepted after {} trials; returning the last generated event as unweighted.", maxAttempts));
    event.weight = 1;
    return event;
}

} // namespace Mustard::inline Physics::inline Generator
