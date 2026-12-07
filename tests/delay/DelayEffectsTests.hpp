// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay_Tests.hpp"
#include "CombFilter_Tests.hpp"
#include "AllPass_Tests.hpp"

#include "RingBuffer_Tests.hpp"
#include "DelayTap_Tests.hpp"
#include "VariableDelayTap_Tests.hpp"
#include "ChorusTap_Tests.hpp"
#include "Chorus_Tests.hpp"
#include "VariableChorusTap_Tests.hpp"
#include "VariableChorus_Tests.hpp"
#include "QuadChorus_Tests.hpp"
#include "VariableQuadChorus_Tests.hpp"
#include "FeedbackDelayNetwork_Tests.hpp"

void TestDelayEffects (TestLog & log)
{
    // single-tap
    TestDelay (log, 0);
    TestCombFilter (log, 0);
    TestAllPass (log, 0);

    // multi-tap
    TestRingBuffer (log, 0);
    TestDelayTap (log, 0);
    TestVariableDelayTap (log, 0);
    TestChorusTap (log, 0);
    TestChorus (log, 0);
    TestVariableChorusTap (log, 1e-14);
    TestVariableChorus (log, 1e-14);
    TestQuadChorus (log, 0);
    TestVariableQuadChorus (log, 1e-14);

    // feedback delay network
    TestFeedbackDelayNetwork (log, 0);
}

#endif
