
#ifndef FilterTests_hpp
#define FilterTests_hpp

#include "LowpassFilter_Tests.hpp"
#include "HighpassFilter_Tests.hpp"
#include "VariableLowpassFilter_Tests.hpp"
#include "VariableHighpassFilter_Tests.hpp"

void TestFilters()
{
    // needs tests for VLPF and VHPF
    TestLowpassFilter();
    TestHighpassFilter();
    TestVariableLowpassFilter();
    TestVariableHighpassFilter();
    cout << "passed - filters" << endl;
}

#endif
