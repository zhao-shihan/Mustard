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

#include "Mustard/CLI/MonteCarloCLI.h++"
#include "Mustard/Env/MPIMonteCarloEnv.h++"
#include "Mustard/Execution/Executor.h++"
#include "Mustard/IO/File.h++"
#include "Mustard/IO/PrettyLog.h++"
#include "Mustard/Math/Vector.h++"
#include "Mustard/Physics/Generator/AcceptanceRejectionGenerator.h++"
#include "Mustard/Physics/Generator/AcceptanceRejectionPhaseSpaceGenerator.h++"
#include "Mustard/Physics/Generator/EventGenerator.h++"
#include "Mustard/Physics/Generator/GENBOD.h++"
#include "Mustard/Physics/Generator/RAMBO.h++"
#include "Mustard/Testing/TestPhaseSpaceGenerator/TestPhaseSpaceGenerator.h++"
#include "Mustard/Utility/LiteralUnit.h++"
#include "Mustard/Utility/PhysicalConstant.h++"

#include "TH2D.h"

#include "muc/math"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace Mustard::Testing {

TestPhaseSpaceGenerator::TestPhaseSpaceGenerator() :
    Subprogram{"TestPhaseSpaceGenerator", "Test Mustard::Physics phase-space generators."} {}

auto TestPhaseSpaceGenerator::Main(int argc, char* argv[]) const -> int {
    Mustard::CLI::MonteCarloCLI<> cli;
    cli->add_argument("n").help("Number of events to generate.").default_value(10'000'000ull).nargs(1).scan<'i', unsigned long long>();
    cli->add_argument("-o", "--output").help("Output file path.").default_value("test_phase_space_generator.root").required().nargs(1);
    cli->add_argument("-m", "--output-mode").help("Output file creation mode.").default_value("RECREATE").required().nargs(1);
    Mustard::Env::MPIMonteCarloEnv env{argc, argv, cli};

    Mustard::ProcessSpecificFile<TFile> file{cli->get("--output"), cli->get("--output-mode")};

    const auto nEvent{cli->get<unsigned long long>("n")};
    const auto nBin{gsl::narrow<int>(muc::llround(std::sqrt(nEvent / 100000)))};
    Mustard::Executor<unsigned long long> executor{"Generation", "Generation", "sample"};

    const auto CheckWeightUpperBound{[](auto& generator, double cmE) {
        const auto upperBound{generator.WeightUpperBound(cmE)};
        const auto upperBoundFromMomenta{generator.WeightUpperBound(Mustard::VectorLor{cmE, {}})};
        if (not std::isfinite(upperBound) or upperBound <= 0) {
            Throw<std::runtime_error>("Invalid weight upper bound.");
        }
        if (not(std::abs(upperBoundFromMomenta / upperBound - 1) < 1e-12)) {
            Throw<std::runtime_error>("Weight upper bound depends on the c.m. energy input overload.");
        }
        for (int i{}; i < 10000; ++i) {
            const auto event{generator(Mustard::VectorLor{cmE, {}})};
            if (event.weight > upperBound * (1 + 1e-9)) {
                Throw<std::runtime_error>("Generated event weight exceeds the upper bound.");
            }
        }
    }};

    const auto CheckAcceptanceRejectionGenerator{[](auto& generator, double cmE) {
        Mustard::AcceptanceRejectionGenerator arGenerator{generator};
        for (int i{}; i < 1000; ++i) {
            const auto event{arGenerator(Mustard::VectorLor{cmE, {}})};
            if (event.weight != 1) {
                Throw<std::runtime_error>("Acceptance-rejection generator returned a non-unit weight.");
            }
        }
    }};

    const auto CheckPhaseSpaceEvent{[](const auto& event, const auto& generator, const Mustard::VectorLor& initialSum) {
        if (event.weight != 1) {
            Throw<std::runtime_error>("Acceptance-rejection phase-space generator returned a non-unit weight.");
        }
        if (event.pdgID != generator.PDGID()) {
            Throw<std::runtime_error>("Acceptance-rejection phase-space generator returned unexpected final-state PDG IDs.");
        }
        if (not std::ranges::all_of(event.p, [](auto&& p) {
                return std::isfinite(p.e()) and std::isfinite(p.px()) and
                       std::isfinite(p.py()) and std::isfinite(p.pz());
            })) {
            Throw<std::runtime_error>("Acceptance-rejection phase-space generator produced a non-finite event.");
        }
        auto finalSum{Mustard::VectorLor{}};
        for (auto&& p : std::as_const(event.p)) {
            finalSum += p;
        }
        // RAMBO rescales momenta with a root finder whose default relative
        // tolerance is about 1e-8, so allow several times that margin here.
        const auto momentumTolerance{1e-7 * std::max(1., initialSum.e())};
        const auto delta{finalSum - initialSum};
        if (std::abs(delta.e()) > momentumTolerance or
            std::abs(delta.px()) > momentumTolerance or
            std::abs(delta.py()) > momentumTolerance or
            std::abs(delta.pz()) > momentumTolerance) {
            Throw<std::runtime_error>("Acceptance-rejection phase-space generator violated four-momentum conservation.");
        }
        for (auto i{0}; i < ssize(event.p); ++i) {
            const auto mass{generator.Mass(i)};
            const auto& p{event.p[i]};
            if (not(p.e() > 0)) {
                Throw<std::runtime_error>("Acceptance-rejection phase-space generator produced a non-positive-energy particle.");
            }
            const auto massScale{std::max({muc::pow(p.e(), 2), mass * mass, 1e-12})};
            if (std::abs(p.m2() - mass * mass) > 1e-9 * massScale) {
                Throw<std::runtime_error>("Acceptance-rejection phase-space generator produced an off-shell particle.");
            }
        }
    }};

    const auto CheckAcceptanceRejectionPhaseSpaceGenerator{[&](auto& generator, double cmE) {
        const Mustard::VectorLor initialSum{cmE, {}};
        for (int i{}; i < 100; ++i) {
            const auto event{generator(initialSum)};
            CheckPhaseSpaceEvent(event, generator, initialSum);
        }
    }};

    const auto CheckAcceptanceRejectionPhaseSpaceGeneratorWithInitialMomenta{[&](auto& generator, const auto& initialMomenta) {
        Mustard::VectorLor initialSum{};
        for (auto&& p : std::as_const(initialMomenta)) {
            initialSum += p;
        }
        for (int i{}; i < 100; ++i) {
            const auto event{generator(initialMomenta)};
            CheckPhaseSpaceEvent(event, generator, initialSum);
        }
    }};

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 2> generator{
            {211, -211},
            {0.1, 0.2 }
        };
        generator.PDGID({-211, 211});
        if (generator.PDGID(0) != -211 or generator.PDGID(1) != 211) {
            Throw<std::runtime_error>("Failed to set final-state PDG IDs.");
        }
        generator.Mass({0.2, 0.1});
        if (not(std::abs(generator.Mass(0) - 0.2) < 1e-15) or not(std::abs(generator.Mass(1) - 0.1) < 1e-15)) {
            Throw<std::runtime_error>("Failed to set final-state masses.");
        }
        if (not(std::abs(generator.SumMass() - 0.3) < 1e-15)) {
            Throw<std::runtime_error>("Failed to get the sum of final-state masses.");
        }
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 1.0);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 3> generator{
            {211, 321, 2212},
            {0.2, 0.1, 0.1 }
        };
        // Excess energy fractions 0.6 and 0.8 straddle the threshold 4.5 * 3^-1.8.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 1.0);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 2.0);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {211, 321, 2212, 211},
            {0.2, 0.1, 0.1,  0.2}
        };
        // Excess energy fractions 0.25 and 0.7 straddle the threshold 4.5 * 4^-1.8.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 0.8);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 2.0);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {211, -11,    12,  22 },
            {0.2, 0.0005, 0.0, 0.0}
        };
        // Two massive and two massless daughters with mass ratio 400 use the threshold 0.01.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 0.202);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 0.3);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {11,       -11,      22,  22 },
            {0.000511, 0.000511, 0.0, 0.0}
        };
        // Equal-mass massive daughters do not use the N = 4 mass-ratio exception.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 0.0012);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 0.003);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {211,  -11,   12,  22 },
            {0.25, 2.475, 0.0, 0.0}
        };
        const auto sumMass{generator.SumMass()};
        // The massive-daughter mass ratio 9.9 is not above 10, so the generic
        // threshold 4.5 * 4^-1.8 applies. Excess energy fractions 0.2 and 0.005
        // are both below this threshold.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.8);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.995);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {211,  -11, 12,  22 },
            {0.25, 2.5, 0.0, 0.0}
        };
        const auto sumMass{generator.SumMass()};
        // The massive-daughter mass ratio 10 does not satisfy m_max / m_min > 10,
        // so the generic threshold 4.5 * 4^-1.8 applies. Excess energy fractions
        // 0.2 and 0.005 are both below this threshold.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.8);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.995);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {211,  -11,   12,  22 },
            {0.25, 2.525, 0.0, 0.0}
        };
        const auto sumMass{generator.SumMass()};
        // The massive-daughter mass ratio 10.1 is above 10, so the N = 4
        // exception threshold 0.01 applies. Excess energy fractions 0.2 and
        // 0.005 straddle this threshold.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.8);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.995);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 4> generator{
            {22,  22,  22,  22 },
            {0.0, 0.0, 0.0, 0.0}
        };
        // All-massless daughters do not form a massive pair, so the N = 4
        // mass-ratio exception does not apply and eta = 1 selects RAMBO.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 1.0);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 5> generator{
            {211, 321, 2212, 211, 22 },
            {0.2, 0.1, 0.1,  0.2, 0.0}
        };
        generator.PDGID(0, 111);
        generator.Mass(0, 0.3);
        if (generator.PDGID(0) != 111 or not(std::abs(generator.Mass(0) - 0.3) < 1e-15) or
            not(std::abs(generator.SumMass() - 0.7) < 1e-15)) {
            Throw<std::runtime_error>("Failed to update backend configuration.");
        }
        {
            const auto event{generator(Mustard::VectorLor{1.0, {}})};
            if (event.pdgID[0] != 111 or not(std::abs(event.p[0].m() - 0.3) < 1e-12)) {
                Throw<std::runtime_error>("Failed to propagate backend configuration to RAMBO.");
            }
        }
        // Excess energy fractions 0.3 and 0.125 straddle the threshold 4.5 * 5^-1.8.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 1.0);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 0.8);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 6> generator{
            {211, 211, 211, 211, 211, 211},
            {0.1, 0.1, 0.1, 0.1, 0.1, 0.1}
        };
        const auto sumMass{generator.SumMass()};
        // Excess energy fractions 0.1 and 0.3 straddle the N = 6 threshold
        // 4.5 * 6^-1.8.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.9);
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, sumMass / 0.7);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 8> generator{
            {22,  22,  22,  22,  22,  22,  22,  22 },
            {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}
        };
        // High-multiplicity all-massless final state; eta = 1 selects RAMBO.
        CheckAcceptanceRejectionPhaseSpaceGenerator(generator, 1.0);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<2, 2> generator{
            {211, -211},
            {0.1, 0.2 }
        };
        const std::array<Mustard::VectorLor, 2> pI{
            Mustard::VectorLor{0.5, {}},
            Mustard::VectorLor{0.5, {}}
        };
        CheckAcceptanceRejectionPhaseSpaceGeneratorWithInitialMomenta(generator, pI);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<2, 3> generator{
            {211, 321, 2212},
            {0.2, 0.1, 0.1 }
        };
        const std::array<Mustard::VectorLor, 2> pI{
            Mustard::VectorLor{0.5, {}},
            Mustard::VectorLor{0.5, {}}
        };
        // Excess energy fraction 0.6 is below the N = 3 threshold 4.5 * 3^-1.8.
        CheckAcceptanceRejectionPhaseSpaceGeneratorWithInitialMomenta(generator, pI);
    }

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<2, 3> generator{
            {211, -11, 22 },
            {0.2, 0.1, 0.0}
        };
        const std::array<Mustard::VectorLor, 2> pI{
            Mustard::VectorLor{1.0, {0.6, 0.0, 0.8} },
            Mustard::VectorLor{1.0, {-0.6, 0.0, 0.8}}
        };
        // The initial state has a non-zero total momentum and c.m. energy 1.2;
        // the excess energy fraction 0.75 is above the N = 3 threshold
        // 4.5 * 3^-1.8.
        CheckAcceptanceRejectionPhaseSpaceGeneratorWithInitialMomenta(generator, pI);
    }

    {
        Mustard::RAMBO<1, 3> masslessRambo{
            {-11, -14, 12},
            {0,   0,   0 }
        };
        const auto masslessWeight{masslessRambo(Mustard::VectorLor{1.0, {}}).weight};
        if (not(std::abs(masslessRambo.WeightUpperBound(1.0) / masslessWeight - 1) < 1e-7)) {
            Throw<std::runtime_error>("Massless RAMBO weight upper bound is not tight.");
        }
        Mustard::GENBOD<1, 2> twoBodyGenbod{
            {211, -211},
            {0.1, 0.2 }
        };
        const auto twoBodyWeight{twoBodyGenbod(Mustard::VectorLor{1.0, {}}).weight};
        if (not(std::abs(twoBodyGenbod.WeightUpperBound(1.0) / twoBodyWeight - 1) < 1e-7)) {
            Throw<std::runtime_error>("Two-body GENBOD weight upper bound is not tight.");
        }
        if (not(std::abs(twoBodyGenbod.SumMass() - 0.3) < 1e-15)) {
            Throw<std::runtime_error>("Incorrect sum of final-state masses.");
        }
        Mustard::RAMBO<1, 3> cachedRambo{
            {211, 321, 2212},
            {0.2, 0.1, 0.1 }
        };
        const auto ramboUpperBound{cachedRambo.WeightUpperBound(1.0)};
        if (cachedRambo.WeightUpperBound(1.0) != ramboUpperBound) {
            Throw<std::runtime_error>("RAMBO weight upper bound was not reused for an identical c.m. energy.");
        }
        const auto ramboUpperBoundAtCloseEnergy{cachedRambo.WeightUpperBound(1.0 * (1 + 1e-12))};
        if (ramboUpperBoundAtCloseEnergy == ramboUpperBound) {
            Throw<std::runtime_error>("RAMBO weight upper bound was reused for a different c.m. energy.");
        }
        cachedRambo.Mass(0, cachedRambo.Mass(0) * (1 + 1e-12));
        if (cachedRambo.WeightUpperBound(1.0 * (1 + 1e-12)) == ramboUpperBoundAtCloseEnergy) {
            Throw<std::runtime_error>("RAMBO weight upper bound was reused for a different mass.");
        }
        cachedRambo.Mass(0, 0.1);
        Mustard::RAMBO<1, 3> freshRambo{
            {211, 321, 2212},
            {0.1, 0.1, 0.1 }
        };
        if (not(std::abs(cachedRambo.WeightUpperBound(1.0) / freshRambo.WeightUpperBound(1.0) - 1) < 1e-15)) {
            Throw<std::runtime_error>("RAMBO weight upper bound cache was not invalidated by a mass change.");
        }
        Mustard::GENBOD<1, 3> cachedGenbod{
            {211, 321, 2212},
            {0.2, 0.1, 0.1 }
        };
        const auto genbodUpperBound{cachedGenbod.WeightUpperBound(1.0)};
        if (cachedGenbod.WeightUpperBound(1.0) != genbodUpperBound) {
            Throw<std::runtime_error>("GENBOD weight upper bound was not reused for an identical c.m. energy.");
        }
        const auto genbodUpperBoundAtCloseEnergy{cachedGenbod.WeightUpperBound(1.0 * (1 + 1e-12))};
        if (genbodUpperBoundAtCloseEnergy == genbodUpperBound) {
            Throw<std::runtime_error>("GENBOD weight upper bound was reused for a different c.m. energy.");
        }
        cachedGenbod.Mass(0, cachedGenbod.Mass(0) * (1 + 1e-12));
        if (cachedGenbod.WeightUpperBound(1.0 * (1 + 1e-12)) == genbodUpperBoundAtCloseEnergy) {
            Throw<std::runtime_error>("GENBOD weight upper bound was reused for a different mass.");
        }
        cachedGenbod.Mass(0, 0.1);
        Mustard::GENBOD<1, 3> freshGenbod{
            {211, 321, 2212},
            {0.1, 0.1, 0.1 }
        };
        if (not(std::abs(cachedGenbod.WeightUpperBound(1.0) / freshGenbod.WeightUpperBound(1.0) - 1) < 1e-15)) {
            Throw<std::runtime_error>("GENBOD weight upper bound cache was not invalidated by a mass change.");
        }
    }

    {
        Mustard::RAMBO<1, 3> rambo{
            {211, 321, 2212},
            {0.2, 0.1, 0.1 }
        };
        const Mustard::RAMBO<1, 3>::RandomState genericRandomState{
            0.11, 0.29, 0.37, 0.43,
            0.17, 0.31, 0.53, 0.59,
            0.23, 0.41, 0.47, 0.61};
        const auto CheckEndpoint{[&](int i, double endpoint) {
            auto u{genericRandomState};
            u[4 * i + 2] = endpoint;
            u[4 * i + 3] = endpoint;
            const auto event{rambo(u, Mustard::VectorLor{1.0, {}})};
            const auto finite{std::isfinite(event.weight) and event.weight > 0 and
                              std::ranges::all_of(event.p, [](auto&& p) {
                                  return std::isfinite(p.e()) and std::isfinite(p.px()) and std::isfinite(p.py()) and std::isfinite(p.pz());
                              })};
            if (not finite) {
                Throw<std::runtime_error>("RAMBO produced an invalid event at a random-state endpoint.");
            }
        }};
        for (auto i{0}; i < 3; ++i) {
            CheckEndpoint(i, 0.);
            CheckEndpoint(i, std::nextafter(1., 0.));
        }
    }

    constexpr auto FillDalitzPlot{[](Mustard::EventGenerator<1, 3>& generator,
                                     double cmE, TH2D& dalitzPlot, TH2D& UnweightedPlot) {
        const auto event{generator({cmE, {}})};
        const auto& [p1, p2, p3]{event.p};
        const auto m12{(p1 + p2).m2()};
        const auto m23{(p2 + p3).m2()};
        dalitzPlot.Fill(m12, m23, event.weight);
        UnweightedPlot.Fill(m12, m23);
    }};

    constexpr auto WritePlot{[](TH2D& dalitzPlot, TH2D& UnweightedPlot) {
        dalitzPlot.Write();
        UnweightedPlot.Write();
    }};

    using namespace Mustard::LiteralUnit::Energy;
    constexpr auto mLc{1869.66_MeV};
    constexpr auto mPi{139.57039_MeV};
    constexpr auto mK{497.677_MeV};
    constexpr auto mP{938.27209_MeV};
    constexpr auto mPiKLow{muc::pow(mPi + mK, 2)};
    constexpr auto mPiKUp{muc::pow(mLc - mP, 2)};
    constexpr auto mKPLow{muc::pow(mK + mP, 2)};
    constexpr auto mKPUp{muc::pow(mLc - mPi, 2)};

    Mustard::GENBOD<1, 3> genbodLc2PiKP({211, -321, 2212}, {mPi, mK, mP});
    CheckWeightUpperBound(genbodLc2PiKP, mLc);
    CheckAcceptanceRejectionGenerator(genbodLc2PiKP, mLc);
    TH2D genbodLc2PiKPDalitzPlot{"GENBOD_Lc2PiKP", "GENBOD_Lc2PiKP", nBin, mPiKLow, mPiKUp, nBin, mKPLow, mKPUp};
    TH2D genbodLc2PiKPUnweighted{"GENBOD_Lc2PiKP_Unweighted", "GENBOD_Lc2PiKP_Unweighted", nBin, mPiKLow, mPiKUp, nBin, mKPLow, mKPUp};
    executor.Run(nEvent, [&](auto) { FillDalitzPlot(genbodLc2PiKP, mLc, genbodLc2PiKPDalitzPlot, genbodLc2PiKPUnweighted); });
    executor.PrintExecutionSummary();
    WritePlot(genbodLc2PiKPDalitzPlot, genbodLc2PiKPUnweighted);

    Mustard::RAMBO<1, 3> ramboLc2PiKP({211, -321, 2212}, {mPi, mK, mP});
    CheckWeightUpperBound(ramboLc2PiKP, mLc);
    CheckAcceptanceRejectionGenerator(ramboLc2PiKP, mLc);
    TH2D ramboLc2PiKPDalitzPlot{"RAMBO_Lc2PiKP", "RAMBO_Lc2PiKP", nBin, mPiKLow, mPiKUp, nBin, mKPLow, mKPUp};
    TH2D ramboLc2PiKPUnweighted{"RAMBO_Lc2PiKP_Unweighted", "RAMBO_Lc2PiKP_Unweighted", nBin, mPiKLow, mPiKUp, nBin, mKPLow, mKPUp};
    executor.Run(nEvent, [&](auto) { FillDalitzPlot(ramboLc2PiKP, mLc, ramboLc2PiKPDalitzPlot, ramboLc2PiKPUnweighted); });
    executor.PrintExecutionSummary();
    WritePlot(ramboLc2PiKPDalitzPlot, ramboLc2PiKPUnweighted);

    using namespace Mustard::PhysicalConstant;
    Mustard::GENBOD<1, 3> genbodMu2ENN({-11, -14, 12}, {electron_mass_c2, 0, 0});
    CheckWeightUpperBound(genbodMu2ENN, muon_mass_c2);
    TH2D genbodMu2ENNDalitzPlot{"GENBOD_Mu2ENN", "GENBOD_Mu2ENN", nBin, 0, muc::pow(muon_mass_c2, 2), nBin, 0, muc::pow(muon_mass_c2, 2)};
    TH2D genbodMu2ENNUnweighted{"GENBOD_Mu2ENN_Unweighted", "GENBOD_Mu2ENN_Unweighted", nBin, 0, muc::pow(muon_mass_c2, 2), nBin, 0, muc::pow(muon_mass_c2, 2)};
    executor.Run(nEvent, [&](auto) { FillDalitzPlot(genbodMu2ENN, muon_mass_c2, genbodMu2ENNDalitzPlot, genbodMu2ENNUnweighted); });
    executor.PrintExecutionSummary();
    WritePlot(genbodMu2ENNDalitzPlot, genbodMu2ENNUnweighted);

    Mustard::RAMBO<1, 3> ramboMu2ENN({-11, -14, 12}, {electron_mass_c2, 0, 0});
    CheckWeightUpperBound(ramboMu2ENN, muon_mass_c2);
    TH2D ramboMu2ENNDalitzPlot{"RAMBO_Mu2ENN", "RAMBO_Mu2ENN", nBin, 0, muc::pow(muon_mass_c2, 2), nBin, 0, muc::pow(muon_mass_c2, 2)};
    TH2D ramboMu2ENNUnweighted{"RAMBO_Mu2ENN_Unweighted", "RAMBO_Mu2ENN_Unweighted", nBin, 0, muc::pow(muon_mass_c2, 2), nBin, 0, muc::pow(muon_mass_c2, 2)};
    executor.Run(nEvent, [&](auto) { FillDalitzPlot(ramboMu2ENN, muon_mass_c2, ramboMu2ENNDalitzPlot, ramboMu2ENNUnweighted); });
    executor.PrintExecutionSummary();
    WritePlot(ramboMu2ENNDalitzPlot, ramboMu2ENNUnweighted);

    Mustard::GENBOD<1, 4> genbodLc2PiKPPi({211, -321, 2212, 211}, {mPi, mK, mP, mPi});
    Mustard::RAMBO<1, 4> ramboLc2PiKPPi({211, -321, 2212, 211}, {mPi, mK, mP, mPi});
    CheckWeightUpperBound(genbodLc2PiKPPi, mLc);
    CheckWeightUpperBound(ramboLc2PiKPPi, mLc);

    {
        Mustard::AcceptanceRejectionPhaseSpaceGenerator<1, 3> generator{
            {111, 111, 111},
            {0.1, 0.1, 0.1}
        };
        const auto threshold{generator.SumMass()};
        bool rejected{};
        try {
            [[maybe_unused]] const auto event{generator(Mustard::Env::RandomEngine(), {threshold, {}})};
        } catch (const std::domain_error&) {
            rejected = true;
        }
        if (not rejected) {
            Throw<std::runtime_error>("Phase-space generator accepted an exactly threshold c.m. energy.");
        }
        rejected = false;
        try {
            [[maybe_unused]] const auto event{generator(Mustard::Env::RandomEngine(), {threshold * 0.9, {}})};
        } catch (const std::domain_error&) {
            rejected = true;
        }
        if (not rejected) {
            Throw<std::runtime_error>("Phase-space generator accepted a c.m. energy below the sum of final-state masses.");
        }
        Mustard::GENBOD<1, 3> genbod{
            {111, 111, 111},
            {0.1, 0.1, 0.1}
        };
        rejected = false;
        try {
            [[maybe_unused]] const auto event{genbod(Mustard::Env::RandomEngine(), {threshold, {}})};
        } catch (const std::domain_error&) {
            rejected = true;
        }
        if (not rejected) {
            Throw<std::runtime_error>("GENBOD accepted an exactly threshold c.m. energy.");
        }
        Mustard::RAMBO<1, 5> rambo{
            {211, 321, 2212, 211, 22 },
            {0.2, 0.1, 0.1,  0.2, 0.0}
        };
        rejected = false;
        try {
            [[maybe_unused]] const auto event{rambo(Mustard::Env::RandomEngine(), {rambo.SumMass(), {}})};
        } catch (const std::domain_error&) {
            rejected = true;
        }
        if (not rejected) {
            Throw<std::runtime_error>("RAMBO accepted an exactly threshold c.m. energy.");
        }
    }

    return EXIT_SUCCESS;
}

} // namespace Mustard::Testing
