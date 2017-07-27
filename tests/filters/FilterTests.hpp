
#ifndef FilterTests_hpp
#define FilterTests_hpp

#include "LowpassFilter_Tests.hpp"
#include "HighpassFilter_Tests.hpp"
#include "VariableLowpassFilter_Tests.hpp"
#include "VariableHighpassFilter_Tests.hpp"

void TestFilters(TestLog & log)
{
    // needs tests for VLPF and VHPF
    TestLowpassFilter(log);
    TestHighpassFilter(log);
    TestVariableLowpassFilter(log);
    TestVariableHighpassFilter(log);
    cout << "passed - filters" << endl;
}

#endif
