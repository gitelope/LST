
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "CombFilter_Tests.hpp"
#include "AllPass_Tests.hpp"

#include "MultiTapDelay_Tests.hpp"
#include "DelayTap_Tests.hpp"
#include "VariableDelayTap_Tests.hpp"
#include "ChorusTap_Tests.hpp"
#include "Chorus_Tests.hpp"
#include "VariableChorusTap_Tests.hpp"
#include "VariableChorus_Tests.hpp"
#include "QuadChorus_Tests.hpp"
#include "VariableQuadChorus_Tests.hpp"
#include "FeedbackDelayNetwork_Tests.hpp"

void TestDelayEffects()
{
    // single-tap
    TestDelay();
    TestCombFilter();
    TestAllPass();

    // multi-tap
    TestMultiTapDelay();
    TestDelayTap();
    TestVariableDelayTap();
    TestChorusTap();
    TestChorus();
    TestVariableChorusTap();
    TestVariableChorus();
    TestQuadChorus();
    TestVariableQuadChorus();
    
    // feedback delay network
    TestFeedbackDelayNetwork();
    
    std::cout << "passed - delay effects" << endl;
}

#endif
