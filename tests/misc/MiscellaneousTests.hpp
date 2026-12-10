// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef MiscellaneousTests_hpp
#define MiscellaneousTests_hpp

#include "ArrayWrapper_Tests.hpp"
#include "ExponentialInterpolator_Tests.hpp"
#include "LinearInterpolator_Tests.hpp"

void TestMiscellaneous (TestLog & log)
{
    TestArrayWrapper (log, 0);
    TestExponentialInterpolator (log, 0);
    TestLinearInterpolator (log, 1e-14);
}

#endif
