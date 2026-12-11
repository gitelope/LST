// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <cstdlib>
#include <iostream>

#include "TestLog.hpp"

#include "convolution/ConvolutionTests.hpp"
#include "delay/DelayEffectsTests.hpp"
#include "filters/FilterTests.hpp"
#include "io/IOTests.hpp"
#include "math/MathTests.hpp"
#include "sampling/SamplingTests.hpp"
#include "graphManager/GraphManagerTests.hpp"
#include "multichannel/MultichannelTests.hpp"
#include "misc/MiscellaneousTests.hpp"

// To make the tests easier to read:
// (Not recommended when possibility of mixing with other libraries exists.)
using namespace lst;

// Tests needed for:
// LookupTable hermite interpolation
// WriteFileToDisk()
// Buffer
//
// ---------------------------------------
// Although all Sources have been updated to incorporate the addition of sampleRequested as
// a parameter to Source::out, I have not yet written the corresponding tests for most of them.
// Here are the classes for which I have written these tests so far:
//
// convolution: none
// delay: AllPass, Chorus, ChorusTap, CombFilter, Delay, DelayTap, QuadChorus, RingBuffer,
//        VariableChorus, VariableChorusTap, VariableDelayTap, VariableQuadChorus
// filters: LowpassFilter
// math: all classes
// misc: all classes
// multichannel: BufferConcatenator
// sampling: TabPlay

int main (int /*argc*/, const char * /*argv*/[])
{
    TestLog log;

    TestSampling (log);
    TestConvolution (log);
    TestDelayEffects (log);
    TestFilters (log);
    TestIO (log);
    TestMath (log);
    TestGraphManager (log);
    TestMultichannel (log);
    TestMiscellaneous (log);

    std::cout << log.formattedResults() << std::endl;

    // A failure status lets ctest and CI notice failed tests.
    return (log.failures() == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
