
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "MultiTapDelay_Tests.hpp"
#include "DelayTap_Tests.hpp"
#include "VariableDelayTap_Tests.hpp"

void TestDelayEffects()
{
    TestDelay();
    TestMultiTapDelay();
    TestDelayTap();
    TestVariableDelayTap();
    std::cout << "passed - delay effects" << endl;
}

#endif
