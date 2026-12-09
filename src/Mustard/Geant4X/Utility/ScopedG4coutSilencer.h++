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

#include "Mustard/Utility/ClassSemanticHelper.h++"

#include <sstream>
#include <streambuf>

namespace Mustard::Geant4X::inline Utility {

/// @brief RAII guard that redirects G4cout to an internal sink within its scope.
/// @details Output written to G4cout while the guard is alive is discarded when the
/// guard is destroyed. This is useful around Geant4 phases that print hard-coded
/// banners regardless of the verbosity level.
class ScopedG4coutSilencer final : public NoncopyableBase {
public:
    /// @brief Construct the guard.
    /// @param silent Whether to silence G4cout. When false, the guard is a no-op.
    explicit ScopedG4coutSilencer(bool silent = true);
    /// @brief Destroy the guard and restore G4cout to its original state.
    ~ScopedG4coutSilencer();

private:
    bool fSilent;
    std::stringbuf fSinkBuf;
    std::streambuf* fOldBuf;
};

} // namespace Mustard::Geant4X::inline Utility
