
#ifndef FilterTests_hpp
#define FilterTests_hpp

#include "LowpassFilter_Tests.hpp"
#include "HighpassFilter_Tests.hpp"

void TestFilters()
{
    // needs tests for VLPF and VHPF
    TestLowpassFilter();
    TestHighpassFilter();
    cout << "passed - filters" << endl;
}

#endif
