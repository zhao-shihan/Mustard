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

cmake_minimum_required(VERSION 3.27)

set(MUSTARD_VERSION_MAJOR 0)
set(MUSTARD_VERSION_MINOR 26)
set(MUSTARD_VERSION_PATCH 1230)
set(MUSTARD_VERSION ${MUSTARD_VERSION_MAJOR}.${MUSTARD_VERSION_MINOR}.${MUSTARD_VERSION_PATCH})

project(Mustard
    VERSION ${MUSTARD_VERSION}
    LANGUAGES CXX)

set(MUSTARD_CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)
list(APPEND CMAKE_MODULE_PATH ${MUSTARD_CMAKE_MODULE_PATH})

# =============================================================================
# Options
# =============================================================================

include(CMakeDependentOption)

# Options (ON/OFF)
option(BUILD_SHARED_LIBS "Build shared libraries." OFF)
option(MUSTARD_BUILD_TESTING "Build Mustard tests." ${PROJECT_IS_TOP_LEVEL})
option(MUSTARD_BUILD_THIRD_PARTY_TESTS "Build tests for third-party dependencies where supported." OFF)
option(MUSTARD_ENABLE_IPO "Enable interprocedural optimization (LTO) for Release builds of Mustard and its tests." ${BUILD_SHARED_LIBS})
option(MUSTARD_ENABLE_MSVC_STD_CONFORMITY "Enable MSVC standard-conformity flags for Mustard (/permissive- /Zc:inline); /Zc:__cplusplus is always exported to MSVC consumers." ON)
option(MUSTARD_FULL_UNITY_BUILD "Build Mustard and its tests with unity build and no batch-size limit." OFF)
option(MUSTARD_SHOW_EVEN_MORE_COMPILER_WARNINGS "Add extra compiler warning flags for Mustard and its tests (GCC: -Weffc++, Clang: -Weverything, MSVC: /Wall)." OFF)
option(MUSTARD_SIGNAL_HANDLER "Build with signal handling; handlers are registered when the environment is constructed." ON)
option(MUSTARD_SILENCE_THIRD_PARTY_WARNINGS "Suppress warnings from CPM-built third-party libraries and their headers." ON)
option(MUSTARD_USE_FFTW "Use FFTW for Fourier transforms." ON)
option(MUSTARD_USE_G4VIS "Build Mustard's Geant4 applications with visualization; Geant4 must itself be built with visualization support." ON)
option(MUSTARD_USE_LIBUNWIND "Use libunwind for stack walking when available; otherwise fall back to the compiler unwind interface. Exact signal-handler traces require libunwind." ON)
option(MUSTARD_USE_MIMALLOC "Use mimalloc as Mustard's memory allocator." ON)
option(MUSTARD_USE_SHARED_MSVC_RT "Use the shared MSVC runtime library (MSVC only); turn off for the static runtime. Try flipping this option on a runtime link error." ON)
option(MUSTARD_USE_STATIC_G4 "Request Geant4 static libraries, falling back to shared libraries if the static component is unavailable." OFF)
option(MUSTARD_WERROR "Treat compilation warnings in Mustard and its tests as errors." OFF)
cmake_dependent_option(MUSTARD_UNITY_BUILD "Build Mustard and its tests with unity build." OFF "NOT MUSTARD_FULL_UNITY_BUILD" ON)
set(MUSTARD_DEBUG_POSTFIX d CACHE STRING "Debug library postfix.")

# =============================================================================
# Check compiler
# =============================================================================

set(MUSTARD_MINIMUM_GCC_VERSION 13)
set(MUSTARD_MINIMUM_CLANG_VERSION 19)
set(MUSTARD_MINIMUM_INTELLLVM_VERSION 2025)
set(MUSTARD_MINIMUM_MSVC_VERSION 19.50)

set(mustard_compiler_okay TRUE)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${MUSTARD_MINIMUM_GCC_VERSION})
        set(mustard_compiler_okay FALSE)
    endif()
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${MUSTARD_MINIMUM_CLANG_VERSION})
        set(mustard_compiler_okay FALSE)
    endif()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "IntelLLVM")
    if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${MUSTARD_MINIMUM_INTELLLVM_VERSION})
        set(mustard_compiler_okay FALSE)
    endif()
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${MUSTARD_MINIMUM_MSVC_VERSION})
        set(mustard_compiler_okay FALSE)
    endif()
else()
    set(mustard_compiler_okay FALSE)
endif()

if(NOT mustard_compiler_okay)
    message(WARNING
        "Compiler ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION} is unknown to Mustard or below its recommended minimum.\n"
        "  Recommended compilers:\n"
        "    GNU Compiler (at least GCC ${MUSTARD_MINIMUM_GCC_VERSION})\n"
        "    LLVM Clang (at least Clang ${MUSTARD_MINIMUM_CLANG_VERSION})\n"
        "    Intel oneAPI DPC++/C++ Compiler (at least IntelLLVM ${MUSTARD_MINIMUM_INTELLLVM_VERSION})\n"
        "    Microsoft Visual C++ (at least MSVC ${MUSTARD_MINIMUM_MSVC_VERSION})\n"
        "  Continuing configuration; the build may fail or behave incorrectly.")
endif()

# =============================================================================
# Installation path
# =============================================================================

if(PROJECT_IS_TOP_LEVEL AND CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set_property(CACHE CMAKE_INSTALL_PREFIX PROPERTY VALUE ${PROJECT_SOURCE_DIR}/install)
endif()
message(STATUS "Mustard install path: ${CMAKE_INSTALL_PREFIX} (add -DCMAKE_INSTALL_PREFIX=<install_path> into CMake command if you wish to change it)")

# =============================================================================
# Compile configs and dependencies
# =============================================================================

# Global compile configs, before adding dependencies
include(MustardGlobalCompileConfig)
# Find and configure dependencies.
include(MustardLookForPackages)
# Compile configs for Mustard itself, after dependencies are added.
include(MustardCompileConfig)

# GNUInstallDirs defines the install directories used by target interfaces.
include(GNUInstallDirs)

# =============================================================================
# Targets
# =============================================================================

add_subdirectory(src)
if(MUSTARD_BUILD_TESTING)
    add_subdirectory(test)
endif()
if(PROJECT_IS_TOP_LEVEL OR MUSTARD_BUILD_TESTING)
    add_subdirectory(tooling)
endif()

# =============================================================================
# Install
# =============================================================================

set_target_properties(Mustard PROPERTIES
    VERSION ${MUSTARD_VERSION}
    SOVERSION ${MUSTARD_VERSION}
    DEBUG_POSTFIX ${MUSTARD_DEBUG_POSTFIX})

if(BUILD_SHARED_LIBS)
    if(APPLE)
        set_target_properties(Mustard PROPERTIES INSTALL_RPATH "@loader_path;@loader_path/../lib")
    else()
        set_target_properties(Mustard PROPERTIES INSTALL_RPATH "$ORIGIN;$ORIGIN/../lib")
    endif()
endif()

install(DIRECTORY src/Mustard
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN *.h++ PATTERN *.inl)
install(TARGETS Mustard EXPORT MustardTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(EXPORT MustardTargets
    NAMESPACE Mustard::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Mustard)

if(MUSTARD_USE_FFTW)
    install(FILES ${MUSTARD_CMAKE_MODULE_PATH}/FindFFTW.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Mustard)
endif()

install(FILES COPYING DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/Mustard)
install(FILES README.md DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/Mustard)

include(CMakePackageConfigHelpers)
configure_package_config_file(
    ${MUSTARD_CMAKE_MODULE_PATH}/MustardConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/MustardConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Mustard)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/MustardConfigVersion.cmake
    COMPATIBILITY ExactVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/MustardConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/MustardConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Mustard)
