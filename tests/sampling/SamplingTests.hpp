// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef SamplingTests_hpp
#define SamplingTests_hpp

#include "LookupTable_Tests.hpp"
#include "TabPlay_Tests.hpp"
#include "LookupOscillator_Tests.hpp"
#include "LookupOscillator2_Tests.hpp"
#include "VariableLookupOscillator_Tests.hpp"
#include "wrapPhase_Tests.hpp"

void TestSampling (TestLog & log)
{
    TestWrapPhase (log, 0);
    TestLookupTable (log, 1e-14);
    TestTabPlay (log, 0);
    TestLookupOscillator (log, 1e-14);
    TestLookupOscillator2 (log, 1e-14);
    TestVariableLookupOscillator (log, 1e-14);
}

#endif
