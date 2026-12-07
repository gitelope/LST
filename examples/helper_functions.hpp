// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef helper_functions_hpp
#define helper_functions_hpp

#include <filesystem>
#include <string>

void Print (std::string const &);

// The path of a file in examples/soundFiles
std::filesystem::path soundFilePath (std::string const & name);

#endif
