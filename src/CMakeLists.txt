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

file(GLOB_RECURSE mustard_src ${CMAKE_CURRENT_SOURCE_DIR}/Mustard/*.c++)
add_library(Mustard ${mustard_src})
add_library(Mustard::Mustard ALIAS Mustard)

# Mustard
target_compile_features(Mustard PUBLIC cxx_std_${MUSTARD_MINIMUM_CXX_STANDARD})
get_target_property(mustard_cxx_standard Mustard CXX_STANDARD)
if(NOT mustard_cxx_standard)
    set(mustard_cxx_standard ${MUSTARD_MINIMUM_CXX_STANDARD})
endif()
if(mustard_cxx_standard GREATER MUSTARD_MINIMUM_CXX_STANDARD)
    message(STATUS "Mustard will be compiled with C++${mustard_cxx_standard} (minimum C++${MUSTARD_MINIMUM_CXX_STANDARD})")
else()
    message(STATUS "Mustard will be compiled with C++${mustard_cxx_standard}")
endif()
target_include_directories(Mustard
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_options(Mustard
    PUBLIC ${MUSTARD_PUBLIC_COMPILE_OPTIONS}
    PRIVATE ${MUSTARD_PRIVATE_COMPILE_OPTIONS})
target_compile_definitions(Mustard
    PUBLIC ${MUSTARD_PUBLIC_COMPILE_DEFINITIONS}
    PRIVATE ${MUSTARD_PRIVATE_COMPILE_DEFINITIONS})
if(MSVC AND BUILD_SHARED_LIBS)
    set_target_properties(Mustard PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

# Generate version header
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/Mustard/Version.inl.in
    ${CMAKE_CURRENT_SOURCE_DIR}/Mustard/Version.inl
    @ONLY)

# System dependencies

# ROOT
target_link_libraries(Mustard PUBLIC ROOT::Core ROOT::Imt ROOT::MathCore ROOT::Hist ROOT::Tree ROOT::ROOTDataFrame ROOT::ROOTNTuple ROOT::RIO)
# Geant4
target_link_libraries(Mustard PUBLIC ${Geant4_LIBRARIES})

# Public dependencies

# mp1 (-> MPI)
target_link_libraries(Mustard PUBLIC mp1::mp1)
# FFTW
if(MUSTARD_USE_FFTW)
    target_link_libraries(Mustard PUBLIC FFTW::Double)
endif()
# Eigen
target_link_libraries(Mustard PUBLIC Eigen3::Eigen)
# yaml-cpp
target_link_libraries(Mustard PUBLIC yaml-cpp::yaml-cpp)
# fmt
target_link_libraries(Mustard PUBLIC fmt::fmt)

# Public light-weight dependencies

# argparse
target_link_libraries(Mustard PUBLIC argparse::argparse)
# envparse
target_link_libraries(Mustard PUBLIC envparse::envparse)
# gtl
target_link_libraries(Mustard PUBLIC gtl)
# Microsoft.GSL
target_link_libraries(Mustard PUBLIC Microsoft.GSL::GSL)
# muc
target_link_libraries(Mustard PUBLIC muc::muc)

# Private dependencies

# backward-cpp
target_link_libraries(Mustard PRIVATE Backward::Interface)
# indicators
target_link_libraries(Mustard PRIVATE indicators::indicators)
# mimalloc
if(MUSTARD_USE_MIMALLOC)
    target_link_libraries(Mustard PRIVATE mimalloc-static)
endif()
