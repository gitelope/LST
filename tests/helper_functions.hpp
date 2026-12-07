// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef helper_functions_hpp
#define helper_functions_hpp

#include <LST/Buffer.hpp>
#include <iostream>

// To make the tests easier to read:
// (Not recommended when possibility of mixing with other libraries exists.)
using namespace lst;

bool areEqual (double a, double b, double threshold);

bool areEqual (Buffer const & a, Buffer const & b, double threshold);
bool areEqual (Buffer const & a, Buffer const & b, int elementsToCompare, double threshold);

bool areEqual (std::vector<Buffer> const & a, std::vector<Buffer> const & b, double threshold);

void PrintBuffer (Buffer const & b);

#endif
