# Copyright (C) 2020-2026  Shihan Zhao and contributors
#
# This file is part of Mustard, an offline software framework for HEP experiments.
#
# Mustard is free software: you can redistribute it and/or modify it under the
# terms of the GNU General Public License as published by the Free Software
# Foundation, either version 3 of the License, or (at your option) any later
# version.
#
# Mustard is distributed in the hope that it will be useful, but WITHOUT ANY
# WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
# A PARTICULAR PURPOSE. See the GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License along with
# Mustard. If not, see <https://www.gnu.org/licenses/>.

# Avoid reusing packages registered in the CMake user package registry (e.g. a
# build-tree Eigen3 left behind by a previous build directory).
set(CMAKE_FIND_USE_PACKAGE_REGISTRY OFF)

# Third-party test switches are forwarded only to CPM-built dependencies where
# supported. yaml-cpp and mp1 build tests only when they are top-level projects,
# so their tests cannot be enabled when Mustard configures them as subprojects.

# =============================================================================
# System-only packages (REQUIRED, no source fallback)
# =============================================================================

# ROOT
set(MUSTARD_ROOT_MINIMUM_REQUIRED 6.36.00)
set(MUSTARD_ROOT_REQUIRED_COMPONENTS Core Imt MathCore Hist Tree ROOTDataFrame ROOTNTuple RIO)
find_package(
    ROOT ${MUSTARD_ROOT_MINIMUM_REQUIRED} REQUIRED
    COMPONENTS ${MUSTARD_ROOT_REQUIRED_COMPONENTS})

# Geant4
set(MUSTARD_G4_MINIMUM_REQUIRED 11.2.0)
set(MUSTARD_G4_REQUIRED_COMPONENTS ui_all gdml)
set(mustard_g4_optional_components "")
if(MUSTARD_USE_G4VIS)
    list(APPEND MUSTARD_G4_REQUIRED_COMPONENTS vis_all)
endif()
if(MUSTARD_USE_STATIC_G4)
    set(mustard_g4_optional_components static)
endif()
# Request static libraries as optional so a missing component falls back to
# shared libraries. The installed config requires static only if it was used.
find_package(
    Geant4 ${MUSTARD_G4_MINIMUM_REQUIRED} REQUIRED
    COMPONENTS ${MUSTARD_G4_REQUIRED_COMPONENTS}
    OPTIONAL_COMPONENTS ${mustard_g4_optional_components})
if(MUSTARD_USE_STATIC_G4 AND Geant4_static_FOUND)
    list(APPEND MUSTARD_G4_REQUIRED_COMPONENTS static)
endif()

# =============================================================================
# CPM.cmake, for package management
# =============================================================================

file(DOWNLOAD
    https://github.com/cpm-cmake/CPM.cmake/releases/download/v0.43.2/CPM.cmake
    ${MUSTARD_CMAKE_MODULE_PATH}/CPM.cmake
    EXPECTED_HASH SHA256=49a3bef91ceb65bb66d57255e12d1ffd22abc2f6408fa9fe4534c544a2f232aa)
set(CPM_SOURCE_CACHE "${PROJECT_SOURCE_DIR}/.cache/cpm" CACHE PATH "CPM source cache directory")
include(CPM)

# =============================================================================
# Suppress warnings from third-party source builds (compiler flags)
# =============================================================================
set(mustard_saved_c_flags "${CMAKE_C_FLAGS}")
set(mustard_saved_cxx_flags "${CMAKE_CXX_FLAGS}")
if(MUSTARD_SILENCE_THIRD_PARTY_WARNINGS)
    if(MSVC)
        set(mustard_third_party_warning_flag /w)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|IntelLLVM)$")
        set(mustard_third_party_warning_flag -w)
    else()
        set(mustard_third_party_warning_flag "")
    endif()
    if(mustard_third_party_warning_flag)
        string(APPEND CMAKE_C_FLAGS " ${mustard_third_party_warning_flag}")
        string(APPEND CMAKE_CXX_FLAGS " ${mustard_third_party_warning_flag}")
    endif()
endif()

# =============================================================================
# Public dependencies (somewhat sorted by dependency order)
# =============================================================================

# CPMFindPackage forwards SYSTEM to CPMAddPackage when it builds a dependency
# from source, so third-party headers are "system" includes for consumers, so
# warnings will be suppressed in those headers

# mp1 (-> MPI)
set(MUSTARD_MP1_MINIMUM_REQUIRED 2.0.1)
CPMFindPackage(
    NAME mp1
    GITHUB_REPOSITORY zhao-shihan/mp1
    VERSION ${MUSTARD_MP1_MINIMUM_REQUIRED}
    GIT_TAG v2.0.1
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "MP1_INSTALL ON" "MP1_BUILD_EXAMPLES OFF")

# FFTW
if(MUSTARD_USE_FFTW)
    file(DOWNLOAD
        https://github.com/egpbos/findFFTW/raw/d449ea0bcbf94a4a1c3dbb2108aa57609a4967ff/FindFFTW.cmake
        ${MUSTARD_CMAKE_MODULE_PATH}/FindFFTW.cmake
        EXPECTED_HASH SHA256=56a669b2496797b9214a60c3c2e0c36be9292d8be0cd5b5c3c56320503e2c2ff)
    set(MUSTARD_FFTW_MINIMUM_REQUIRED 3.3.11)
    CPMFindPackage(
        NAME FFTW
        VERSION ${MUSTARD_FFTW_MINIMUM_REQUIRED}
        URL "https://fftw.org/fftw-${MUSTARD_FFTW_MINIMUM_REQUIRED}.tar.gz"
        SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
        OPTIONS "CMAKE_POLICY_VERSION_MINIMUM 3.5" # Remove this option in next FFTW release!
        "BUILD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}"
        "DISABLE_FORTRAN ON")
endif()

# Eigen
set(MUSTARD_EIGEN_MINIMUM_REQUIRED 5.0.0)
CPMFindPackage(
    NAME Eigen3
    COMPONENTS unsupported
    GITLAB_REPOSITORY libeigen/eigen
    VERSION ${MUSTARD_EIGEN_MINIMUM_REQUIRED}
    GIT_TAG ${MUSTARD_EIGEN_MINIMUM_REQUIRED} # Eigen doesn't use standard tagging...
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "EIGEN_BUILD_TESTING ${MUSTARD_BUILD_THIRD_PARTY_TESTS}"
    "EIGEN_BUILD_CMAKE_PACKAGE ON")

# yaml-cpp
set(MUSTARD_YAML_CPP_MINIMUM_REQUIRED 0.9.0)
CPMFindPackage(
    NAME yaml-cpp
    GITHUB_REPOSITORY jbeder/yaml-cpp
    VERSION ${MUSTARD_YAML_CPP_MINIMUM_REQUIRED}
    GIT_TAG yaml-cpp-${MUSTARD_YAML_CPP_MINIMUM_REQUIRED} # yaml-cpp doesn't use standard tagging...
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "YAML_CPP_BUILD_TOOLS OFF"
    "YAML_CPP_INSTALL ON"
    "YAML_CPP_FORMAT_SOURCE OFF"
    "YAML_CPP_BUILD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}"
    "YAML_MSVC_SHARED_RT ${MUSTARD_USE_SHARED_MSVC_RT}")

# fmt
set(MUSTARD_FMT_MINIMUM_REQUIRED 12.2.1)
CPMFindPackage(
    NAME fmt
    GITHUB_REPOSITORY fmtlib/fmt
    VERSION ${MUSTARD_FMT_MINIMUM_REQUIRED}
    GIT_TAG ${MUSTARD_FMT_MINIMUM_REQUIRED} # fmt doesn't use standard tagging...
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "FMT_INSTALL ON"
    "FMT_TEST ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# =============================================================================
# Public light-weight dependencies (sorted alphabetically)
# =============================================================================

# argparse
set(MUSTARD_ARGPARSE_MINIMUM_REQUIRED 3.2)
CPMFindPackage(
    NAME argparse
    GITHUB_REPOSITORY p-ranav/argparse
    VERSION ${MUSTARD_ARGPARSE_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "ARGPARSE_INSTALL ON"
    "ARGPARSE_BUILD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# envparse
set(MUSTARD_ENVPARSE_MINIMUM_REQUIRED 1.0.0)
CPMFindPackage(
    NAME envparse
    GITHUB_REPOSITORY zhao-shihan/envparse
    VERSION ${MUSTARD_ENVPARSE_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "ENVPARSE_INSTALL ON"
    "ENVPARSE_TEST ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# gtl
set(MUSTARD_GTL_MINIMUM_REQUIRED 1.3.1)
CPMFindPackage(
    NAME gtl
    GITHUB_REPOSITORY greg7mdp/gtl
    VERSION ${MUSTARD_GTL_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "GTL_INSTALL ON"
    "GTL_BUILD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# Microsoft.GSL
set(MUSTARD_MSGSL_MINIMUM_REQUIRED 5.0.1)
CPMFindPackage(
    NAME Microsoft.GSL
    GITHUB_REPOSITORY microsoft/GSL
    VERSION ${MUSTARD_MSGSL_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "GSL_INSTALL ON"
    "GSL_TEST ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# muc
set(MUSTARD_MUC_MINIMUM_REQUIRED 0.26.1217)
CPMFindPackage(
    NAME muc
    GITHUB_REPOSITORY zhao-shihan/muc
    VERSION ${MUSTARD_MUC_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "MUC_INSTALL ON"
    "MUC_TEST ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# =============================================================================
# Private dependencies (somewhat sorted by dependency order)
# =============================================================================

# backward-cpp
set(MUSTARD_BACKWARD_MINIMUM_REQUIRED 2.0.0)
if(WIN32 OR MUSTARD_USE_LIBUNWIND)
    set(mustard_backward_unwinder AUTO)
else()
    # A comma, not a semicolon: CPM passes OPTIONS as CMake arguments and would split a
    # semicolon-separated list into two options.
    set(mustard_backward_unwinder "unwind,backtrace")
endif()
CPMFindPackage(
    NAME Backward
    GITHUB_REPOSITORY zhao-shihan/backward-cpp
    VERSION ${MUSTARD_BACKWARD_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "BACKWARD_SHARED OFF"
    "BACKWARD_INSTALL ON"
    "BACKWARD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}"
    "BACKWARD_UNWINDER ${mustard_backward_unwinder}")

# indicators
set(MUSTARD_INDICATORS_MINIMUM_REQUIRED 2.3.2)
CPMFindPackage(
    NAME indicators
    GITHUB_REPOSITORY zhao-shihan/indicators
    VERSION ${MUSTARD_INDICATORS_MINIMUM_REQUIRED}
    SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
    OPTIONS "INDICATORS_INSTALL ON" "INDICATORS_PACKAGE OFF"
    "INDICATORS_BUILD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")

# mimalloc
set(MUSTARD_MIMALLOC_MINIMUM_REQUIRED 3.7.0)
if(MUSTARD_USE_MIMALLOC)
    CPMFindPackage(
        NAME mimalloc
        GITHUB_REPOSITORY microsoft/mimalloc
        VERSION ${MUSTARD_MIMALLOC_MINIMUM_REQUIRED}
        SYSTEM ${MUSTARD_SILENCE_THIRD_PARTY_WARNINGS}
        OPTIONS "MI_OVERRIDE OFF"
        "MI_OSX_INTERPOSE OFF"
        "MI_OSX_ZONE OFF"
        "MI_BUILD_SHARED OFF"
        "MI_BUILD_OBJECT OFF"
        "MI_BUILD_TESTS ${MUSTARD_BUILD_THIRD_PARTY_TESTS}")
endif()

# =============================================================================
# Restore Mustard's own compile flags
# =============================================================================
set(CMAKE_C_FLAGS "${mustard_saved_c_flags}")
set(CMAKE_CXX_FLAGS "${mustard_saved_cxx_flags}")
