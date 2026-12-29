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

# This file is included after dependency discovery.

# =============================================================================
# C++ standard
# =============================================================================

# Mustard's minimum required C++ standard; CMAKE_CXX_STANDARD may select a higher one.
set(MUSTARD_MINIMUM_CXX_STANDARD 20)
if(PROJECT_IS_TOP_LEVEL AND CMAKE_CXX_STANDARD)
    if(CMAKE_CXX_STANDARD LESS MUSTARD_MINIMUM_CXX_STANDARD)
        message(FATAL_ERROR "Mustard requires C++${MUSTARD_MINIMUM_CXX_STANDARD} or later")
    endif()
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =============================================================================
# C++ extensions
# =============================================================================

set(CMAKE_CXX_EXTENSIONS OFF)

# =============================================================================
# Unity build for Mustard
# =============================================================================

if(MUSTARD_UNITY_BUILD)
    set(CMAKE_UNITY_BUILD ON)
    if(MUSTARD_FULL_UNITY_BUILD)
        set(CMAKE_UNITY_BUILD_BATCH_SIZE 0)
    else()
        set(CMAKE_UNITY_BUILD_BATCH_SIZE 8)
    endif()
    if(CMAKE_UNITY_BUILD_BATCH_SIZE GREATER 0)
        message(STATUS "Unity build enabled for Mustard (batch size: ${CMAKE_UNITY_BUILD_BATCH_SIZE})")
    else()
        message(STATUS "Unity build enabled for Mustard (batch size: unlimited)")
    endif()
endif()

# =============================================================================
# LTO/IPO for Mustard
# =============================================================================

if(MUSTARD_ENABLE_IPO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT mustard_enable_ipo_supported
        OUTPUT mustard_ipo_supported_error)
    if(mustard_enable_ipo_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
        message(STATUS "LTO/IPO enabled for release configurations of Mustard")
    else()
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE OFF)
        message(NOTICE "***Notice: LTO/IPO not supported. Turning off CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE\n${mustard_ipo_supported_error}")
    endif()
endif()

# =============================================================================
# Compile options and definitions for Mustard
# =============================================================================

set(MUSTARD_PUBLIC_COMPILE_OPTIONS "")
set(MUSTARD_PRIVATE_COMPILE_OPTIONS "")
set(MUSTARD_PUBLIC_COMPILE_DEFINITIONS "")
set(MUSTARD_PRIVATE_COMPILE_DEFINITIONS "")

# =============================================================================
# Compile warnings for Mustard and its tests
# =============================================================================

# More warnings
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS -Wall -Wextra -Wduplicated-cond -Wnon-virtual-dtor -pedantic -Wundef -Wunused-macros)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(Clang|IntelLLVM)$")
    list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS -WCL4 -Wmove -Wnon-virtual-dtor -pedantic -Wundef -Wunused-macros)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS /W4)
endif()

# Even more warnings, if required
if(MUSTARD_SHOW_EVEN_MORE_COMPILER_WARNINGS)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS -Weffc++)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(Clang|IntelLLVM)$")
        list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS -Weverything)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS /Wall)
    endif()
endif()

# =============================================================================
# Other option-controlled compile settings for Mustard
# =============================================================================

if(MUSTARD_SIGNAL_HANDLER)
    list(APPEND MUSTARD_PRIVATE_COMPILE_DEFINITIONS MUSTARD_SIGNAL_HANDLER=1)
else()
    list(APPEND MUSTARD_PRIVATE_COMPILE_DEFINITIONS MUSTARD_SIGNAL_HANDLER=0)
endif()

if(MUSTARD_USE_G4VIS)
    list(APPEND MUSTARD_PUBLIC_COMPILE_DEFINITIONS MUSTARD_USE_G4VIS=1)
else()
    list(APPEND MUSTARD_PUBLIC_COMPILE_DEFINITIONS MUSTARD_USE_G4VIS=0)
endif()

if(MUSTARD_USE_MIMALLOC)
    list(APPEND MUSTARD_PRIVATE_COMPILE_DEFINITIONS MUSTARD_USE_MIMALLOC=1)
else()
    list(APPEND MUSTARD_PRIVATE_COMPILE_DEFINITIONS MUSTARD_USE_MIMALLOC=0)
endif()

# Mustard's public headers require a conforming __cplusplus value on MSVC.
list(APPEND MUSTARD_PUBLIC_COMPILE_OPTIONS
    "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/Zc:__cplusplus>")

if(MUSTARD_ENABLE_MSVC_STD_CONFORMITY AND CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    # Enable standard-conformity for Mustard itself.
    list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS /permissive- /Zc:inline)
    message(STATUS "MSVC standard-conformity enabled (/permissive- /Zc:inline)")
    # Allow use of non-secure CRT functions.
    list(APPEND MUSTARD_PRIVATE_COMPILE_DEFINITIONS _CRT_SECURE_NO_WARNINGS=1)
endif()

if(MUSTARD_WERROR)
    if(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|IntelLLVM)$")
        list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS -Werror)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        list(APPEND MUSTARD_PRIVATE_COMPILE_OPTIONS /WX)
    endif()
endif()

# =============================================================================
# MPI-induced compile definitions for Mustard
# =============================================================================

# Inform OpenMPI not to bring mpicxx in; this is necessary for most cases.
list(APPEND MUSTARD_PUBLIC_COMPILE_DEFINITIONS OMPI_SKIP_MPICXX=1)

# Inform MPICH and derivatives not to bring mpicxx in; this seems unnecessary but is more consistent.
list(APPEND MUSTARD_PUBLIC_COMPILE_DEFINITIONS MPICH_SKIP_MPICXX=1)

# =============================================================================
# Eigen-induced compile settings for Mustard
# =============================================================================

# Inform Eigen not to enable multithreading, though we are not using OpenMP. It is safer to do so.
list(APPEND MUSTARD_PUBLIC_COMPILE_DEFINITIONS EIGEN_DONT_PARALLELIZE=1)

# If option is set, inform Eigen to use FFTW as the default backend for FFT.
if(MUSTARD_USE_FFTW)
    list(APPEND MUSTARD_PUBLIC_COMPILE_DEFINITIONS EIGEN_FFTW_DEFAULT=1)
endif()

# Suppress a false warning from Eigen. Keep these in the public interface:
# consumers include Mustard headers that pull in Eigen, and may build with -Werror.
list(APPEND MUSTARD_PUBLIC_COMPILE_OPTIONS
    "$<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-array-bounds>"
    "$<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-maybe-uninitialized>")

# =============================================================================
# GTL-induced compile options for Mustard
# =============================================================================

# Suppress a warning from GTL. Keep this in the public interface for the same
# reason as the Eigen suppressions above.
list(APPEND MUSTARD_PUBLIC_COMPILE_OPTIONS
    "$<$<COMPILE_LANG_AND_ID:CXX,GNU>:-Wno-interference-size>")
