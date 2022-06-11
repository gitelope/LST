

#include <iostream>
#include <cassert>
#include <vector>

// any two scalar quantities separated by this distance or less will be considered equal
const double THRESHOLD = 1e-14; // ideally this would be tailored to each test

bool areEqual (std::vector<double> const & a, std::vector<double> const & b, double threshold);
bool areEqual (double a, double b, double threshold);
template <typename T>
void PrintVector (std::vector<T> const & v);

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


// test floating-point vectors for equality by comparing difference
// to a threshold.
bool areEqual(std::vector<double> const & a,
              std::vector<double> const & b,
              double threshold)
{
    assert(a.size() == b.size());
    
    bool equality = true;
    for (std::size_t i =0; i < a.size(); ++i) {
        if( std::abs(a[i] - b[i]) > threshold )
            equality = false;
    }
    return equality;
}

bool areEqual(double a,
              double b,
              double threshold)
{

    if( std::abs(a - b) > threshold ) return false;
    else return true;
}

template <typename T>
void PrintVector(std::vector<T> const & v)
{
    for (auto const & element : v) std::cout << element << std::endl;
}
