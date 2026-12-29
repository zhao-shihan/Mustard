# Mustard

[![GitHub License](https://img.shields.io/github/license/zhao-shihan/Mustard)](COPYING)
![GitHub Created At](https://img.shields.io/github/created-at/zhao-shihan/Mustard)
![GitHub top language](https://img.shields.io/github/languages/top/zhao-shihan/Mustard?color=f34b7d)
![GitHub repo size](https://img.shields.io/github/repo-size/zhao-shihan/Mustard)
[![Build and Test (AMD64 GNU/Linux)](https://github.com/zhao-shihan/Mustard/actions/workflows/build-and-test-amd64-gnu-linux.yml/badge.svg)](https://github.com/zhao-shihan/Mustard/actions/workflows/build-and-test-amd64-gnu-linux.yml)

**Mustard** is a modern, high-performance offline software framework designed for particle physics experiments. It provides a generic architecture with core features including:
- **Distributed computing:** Scalable parallel processing capabilities.
- **Unified detector description:** A consistent interface for handling detector description.
- **Data processing framework:** High-level data models abstractions and data processing framworks to simplify simulation and analysis workflows.
- **Physics:** An event generator framework and a set of Geant4 physics and processes.
- **Many utilities:** Useful functions, classes, wrappers and etc. to speed up development and improve runtime performance.

This framework serves as the core component of the [**MACE offline software (MACESW)**](https://github.com/zhao-shihan/MACESW) and was originally developed as part of that project.

- [Mustard](#mustard)
  - [Building from Source](#building-from-source)
    - [Prerequisites](#prerequisites)
      - [Toolchain](#toolchain)
      - [Required dependencies](#required-dependencies)
      - [Optional dependencies](#optional-dependencies)
  - [Projects using this library](#projects-using-this-library)
  - [Citation](#citation)

## Building from Source

This section guides you through building Mustard from source.

Configure, build, and install with:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build
```
The default install prefix is `<repo>/install`; pass `-DCMAKE_INSTALL_PREFIX=<path>` to change it.

### Prerequisites

#### Toolchain

- **C++ compiler:** GCC ≥ 13, LLVM Clang ≥ 19, IntelLLVM ≥ 2025, or MSVC ≥ 19.50
- **C++ standard:** C++20 or later
- **C++ standard library:** libstdc++ ≥ 13 or equivalent
- **Build system:** CMake ≥ 3.27, and GNU Make or Ninja or equivalent

Mustard's CMake warns when the compiler is unknown or below these versions.

#### Required dependencies

Mustard requires the following external libraries to be installed on your system:

| Library                                    | Min version | Remarks                       |
| :----------------------------------------- | :---------- | :---------------------------- |
| [**Eigen3**](https://eigen.tuxfamily.org/) | 5.0.0       | Requires unsupported module   |
| [**Geant4**](https://geant4.org/)          | 11.2.0      | Requires `ui_all` and `gdml`  |
| [**ROOT**](https://root.cern/)             | 6.36.00     |                               |
| [**MPI**](https://www.mpi-forum.org/)      | 4.1         | MPICH, OpenMPI, or equivalent |

Mustard requests the Geant4 `ui_all` and `gdml` components; the default
`MUSTARD_USE_G4VIS=ON` also requires `vis_all`.

The following dependencies are required, but built-in if not found.

| Library                                                                     | Min version | Description                                              |
| :-------------------------------------------------------------------------- | :---------- | :------------------------------------------------------- |
| [**argparse**](https://github.com/p-ranav/argparse)                         | 3.2         | Argument parsing for modern C++                          |
| [**zhao-shihan/backward-cpp**](https://github.com/zhao-shihan/backward-cpp) | 2.0.0       | A beautiful stack trace pretty printer for C++           |
| [**envparse**](https://github.com/zhao-shihan/envparse)                     | 1.0.0       | A simple, header-only environment variable parser in C++ |
| [**fmt**](https://github.com/fmtlib/fmt)                                    | 12.2.1      | A modern formatting library                              |
| [**greg7mdp/gtl**](https://github.com/greg7mdp/gtl)                         | 1.3.1       | Greg's Template Library of useful classes                |
| [**zhao-shihan/indicators**](https://github.com/zhao-shihan/indicators)     | 2.3.2       | Activity Indicators for Modern C++                       |
| [**Microsoft.GSL**](https://github.com/Microsoft/GSL)                       | 5.0.1       | ISO C++ guidelines support library                       |
| [**mp1**](https://github.com/zhao-shihan/mp1)                               | 2.0.1       | A thin, typed, header-only C++20 wrapper for MPI         |
| [**muc**](https://github.com/zhao-shihan/muc)                               | 0.26.1217   | A standard non-standard C++ library                      |
| [**yaml-cpp**](https://github.com/jbeder/yaml-cpp)                          | 0.9.0       | A YAML parser and emitter in C++                         |

#### Optional dependencies

The following dependencies are optional. Geant4, FFTW and mimalloc are required when their
options are set; the stack trace backends are detected by probing, so a missing one only makes
crash reports less informative.

| Library                                                           | Min version | Remarks                                                                                                                     |
| :---------------------------------------------------------------- | :---------- | :-------------------------------------------------------------------------------------------------------------------------- |
| [**Geant4**](https://geant4.org/) visualization component         | N/A         | Required when `MUSTARD_USE_G4VIS` is set                                                                                    |
| [**Geant4**](https://geant4.org/) static library                  | N/A         | Preferred when `MUSTARD_USE_STATIC_G4` is set; shared libraries are used if unavailable                                     |
| [**FFTW**](https://fftw.org/)                                     | 3.3.11      | Required when `MUSTARD_USE_FFTW` is set (built-in if not found)                                                             |
| [**mimalloc**](https://github.com/microsoft/mimalloc)             | 3.7.0       | Required when `MUSTARD_USE_MIMALLOC` is set (built-in if not found)                                                         |
| [**libunwind**](https://github.com/libunwind/libunwind)           | 1.3         | Used when `MUSTARD_USE_LIBUNWIND` is set and backward-cpp finds it usable; without it signal-handler traces are approximate |
| [**elfutils**](https://sourceware.org/elfutils/) (`libdw`)        | N/A         | Probed by backward-cpp for symbolization; without it (or libbfd/libdwarf) traces lose file and line                         |
| [**binutils**](https://www.gnu.org/software/binutils/) (`libbfd`) | N/A         | Probed by backward-cpp for symbolization                                                                                    |
| [**libdwarf**](https://github.com/davea42/libdwarf-code)          | N/A         | Probed by backward-cpp for symbolization; needs the modern libdwarf API (0.9.0+)                                            |

backward-cpp selects its stack walker (`BACKWARD_UNWINDER`) and its symbolizer
(`BACKWARD_SYMBOLIZER`) from preference lists, probing each candidate by compiling and
linking; the configure log reports both choices. libunwind 1.3 or later is recommended to
unwind signal frames.

## Projects using this library

Mustard has been used as the framework for the following projects:

- [**MACESW**](https://github.com/zhao-shihan/MACESW): Muonium-to-Antimuonium Conversion Experiment (MACE) offline software
- [**MusAirS**](https://github.com/zhao-shihan/MusAirS): An air shower simulation tool
- [**Musae**](https://doi.org/10.1063/5.0273373): **Mu**Grid **s**imul**a**tion infrastructur**e**, or **Mu**on **s**cattering and **a**bsorption tomography simulation softwar**e**
- [**CRmuSRSW**](https://arxiv.org/abs/2505.13877): CRmuSR (Cosmic-ray muSR) offline software

They are also examples demonstrating the usage of Mustard.

If you are aware of other projects using this library, please let me know by email or by submitting an issue.

## Citation

If you use Mustard in your research, please cite the following papers:

**BAI Ai-Yu, CAI Hanjie, CHEN Chang-Lin, et al. (MACE working group).**  
**Conceptual Design of the Muonium-to-Antimuonium Conversion Experiment (MACE)** [J].  
*Nucl. Sci. Tech.*, 2026, 37: 57. DOI: 10.1007/s41365-025-01876-0. arXiv: 2410.18817 [hep-ex].  
https://doi.org/10.1007/s41365-025-01876-0.
