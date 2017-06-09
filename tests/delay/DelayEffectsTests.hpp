
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "MultiTapDelay_Tests.hpp"
#include "DelayTap_Tests.hpp"
#include "VariableDelayTap_Tests.hpp"
#include "ChorusTap_Tests.hpp"
#include "Chorus_Tests.hpp"
//#include "VariableChorusTap_Tests.hpp"

void TestDelayEffects()
{
    // single-tap
    TestDelay();

    // multi-tap
    TestMultiTapDelay();
    TestDelayTap();
    TestVariableDelayTap();
    TestChorusTap();
    TestChorus();
    //TestVariableChorusTap();
    std::cout << "passed - delay effects" << endl;
}

#endif
