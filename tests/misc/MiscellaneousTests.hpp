
#ifndef MiscellaneousTests_hpp
#define MiscellaneousTests_hpp

#include "ArrayWrapper_Tests.hpp"
#include "LinearInterpolator_Tests.hpp"

void TestMiscellaneous (TestLog & log)
{
    TestArrayWrapper (log, 0);
    TestLinearInterpolator (log, 1e-14);
}

#endif
