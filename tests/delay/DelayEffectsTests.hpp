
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

void TestDelayEffects(TestLog & log)
{
    // single-tap
    TestDelay(log);
    TestCombFilter(log);
    TestAllPass(log);

    // multi-tap
    TestMultiTapDelay(log);
    TestDelayTap(log);
    TestVariableDelayTap(log);
    TestChorusTap(log);
    TestChorus(log);
    TestVariableChorusTap(log);
    TestVariableChorus(log);
    TestQuadChorus(log);
    TestVariableQuadChorus(log);
    
    // feedback delay network
    TestFeedbackDelayNetwork(log);
    
    std::cout << "passed - delay effects" << endl;
}

#endif
