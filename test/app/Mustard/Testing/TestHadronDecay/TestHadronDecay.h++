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

#include "Mustard/Application/Subprogram.h++"

#include <string>

namespace Mustard::Testing {

class TestHadronDecay : public Application::Subprogram {
public:
    TestHadronDecay();
    auto Main(int argc, char* argv[]) const -> int override;

protected:
    TestHadronDecay(std::string name, std::string description, std::string physicsList);

private:
    std::string fPhysicsList;
};

} // namespace Mustard::Testing
