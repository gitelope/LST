
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "MultiTapDelay_Tests.hpp"
#include "DelayTap_Tests.hpp"
#include "VariableDelayTap_Tests.hpp"
#include "ChorusTap_Tests.hpp"

void TestDelayEffects()
{
    // single-tap
    TestDelay();

    // multi-tap
    TestMultiTapDelay();
    TestDelayTap();
    TestVariableDelayTap();
    TestChorusTap();
    std::cout << "passed - delay effects" << endl;
}

#endif
