
#include <iostream>

#include "TestLog.hpp"

#include "convolution/ConvolutionTests.hpp"
#include "delay/DelayEffectsTests.hpp"
#include "filters/FilterTests.hpp"
#include "math/MathTests.hpp"
#include "sampling/SamplingTests.hpp"
#include "graphManager/GraphManagerTests.hpp"
#include "multichannel/MultichannelTests.hpp"
#include "misc/MiscellaneousTests.hpp"

int main (int /*argc*/, const char * /*argv*/[])
{
    TestLog log;

    TestSampling (log);
    TestConvolution (log);
    TestDelayEffects (log);
    TestFilters (log);
    TestMath (log);
    TestGraphManager (log);
    TestMultichannel (log);
    TestMiscellaneous (log);

    std::cout << log.formattedResults() << std::endl;

    return 0;
}
