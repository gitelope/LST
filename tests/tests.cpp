

#include <iostream>
#include <cassert>
#include <vector>

// any two scalar quantities separated by this distance or less will be considered equal
const double THRESHOLD = 1e-14; // ideally this would be tailored to each test

#include "lst/DummySource.hpp"
#include "TestLog.hpp"
#include "convolution/ConvolutionTests.hpp"
#include "delay/DelayEffectsTests.hpp"
#include "filters/FilterTests.hpp"
#include "math/MathTests.hpp"
#include "sampling/SamplingTests.hpp"
#include "graphManager/GraphManagerTests.hpp"
#include "multichannel/MultichannelTests.hpp"
#include "misc/MiscellaneousTests.hpp"

int main (int argc, const char * argv[])
{
    TestLog log;

    TestSampling(log);
    TestConvolution(log);
    TestDelayEffects(log);
    TestFilters(log);
    TestMath(log);
    TestGraphManager(log);
    TestMultichannel(log);
    TestMiscellaneous(log);

    std::cout << log.formattedResults() << std::endl;

    return 0;
}
