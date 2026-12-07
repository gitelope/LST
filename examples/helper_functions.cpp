// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <iostream>
#include "helper_functions.hpp"

void Print (std::string const & s)
{
    std::cout << "\n\t" << s << "\n" << std::endl;
}

// LST_SOUND_FILES_DIR is the absolute path of examples/soundFiles,
// defined by each build system for the example targets.
std::filesystem::path soundFilePath (std::string const & name)
{
    return std::filesystem::path {LST_SOUND_FILES_DIR} / name;
}
