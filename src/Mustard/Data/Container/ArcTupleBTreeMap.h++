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

#include "Mustard/Data/Model.h++"
#include "Mustard/Data/Object/Tuple.h++"
#include "Mustard/Memory/Allocator.h++"

#include "gtl/btree.hpp"

#include <utility>

namespace Mustard::Data::inline Container {

/// @brief B-tree ordered map from keys to ArcTuple values
/// @tparam AKey Key type
/// @tparam M Tuple model type
/// @tparam ACompare Key comparator type
/// @tparam AAlloc Allocator type for key-value pairs
template<typename AKey, Modelized M,
         typename ACompare = gtl::Less<AKey>,
         typename AAlloc = Allocator<std::pair<const AKey, ArcTuple<M>>>>
class ArcTupleBTreeMap : public gtl::btree_map<AKey, ArcTuple<M>, ACompare, AAlloc> {
public:
    /// @brief Tuple model of mapped type
    using Model = M;

public:
    /// @brief Inherit all btree_map constructors
    using gtl::btree_map<AKey, ArcTuple<M>, ACompare, AAlloc>::btree_map;
    /// @brief Inherit all btree_map assignment operators
    using gtl::btree_map<AKey, ArcTuple<M>, ACompare, AAlloc>::operator=;
};

/// @brief B-tree ordered multimap from keys to ArcTuple values
/// @tparam AKey Key type
/// @tparam M Tuple model type
/// @tparam ACompare Key comparator type
/// @tparam AAlloc Allocator type for key-value pairs
template<typename AKey, Modelized M,
         typename ACompare = gtl::Less<AKey>,
         typename AAlloc = Allocator<std::pair<const AKey, ArcTuple<M>>>>
class ArcTupleBTreeMultiMap : public gtl::btree_multimap<AKey, ArcTuple<M>, ACompare, AAlloc> {
public:
    /// @brief Tuple model of mapped type
    using Model = M;

public:
    /// @brief Inherit all btree_multimap constructors
    using gtl::btree_multimap<AKey, ArcTuple<M>, ACompare, AAlloc>::btree_multimap;
    /// @brief Inherit all btree_multimap assignment operators
    using gtl::btree_multimap<AKey, ArcTuple<M>, ACompare, AAlloc>::operator=;
};

} // namespace Mustard::Data::inline Container
