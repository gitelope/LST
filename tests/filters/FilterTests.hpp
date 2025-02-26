
#ifndef FilterTests_hpp
#define FilterTests_hpp

#include "LowpassFilter_Tests.hpp"
#include "HighpassFilter_Tests.hpp"
#include "VariableLowpassFilter_Tests.hpp"
#include "VariableHighpassFilter_Tests.hpp"
#include "BiquadCascade_Tests.hpp"

void TestFilters (TestLog & log)
{
    // needs tests for VLPF and VHPF
    TestLowpassFilter (log, 0);
    TestHighpassFilter (log, 0);
    TestVariableLowpassFilter (log, 0);
    TestVariableHighpassFilter (log, 0);
    TestBiquadCascade (log, 0);
}

#endif
