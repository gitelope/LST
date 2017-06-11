
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "MultiTapDelay_Tests.hpp"
#include "DelayTap_Tests.hpp"
#include "VariableDelayTap_Tests.hpp"
#include "ChorusTap_Tests.hpp"
#include "Chorus_Tests.hpp"
#include "VariableChorusTap_Tests.hpp"
#include "VariableChorus_Tests.hpp"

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
    TestVariableChorusTap();
    TestVariableChorus();
    std::cout << "passed - delay effects" << endl;
}

#endif
