

#include <iostream>
#include <memory>
#include <cassert>
#include <vector>

#include "Source.hpp"

using std::endl;
using std::cout;

// any two scalar quantities separated by this distance or less will be considered equal
const double THRESHOLD = 1e-14; // ideally this would be tailored to each test
bool areEqual(std::vector<double> const & a, std::vector<double> const & b, double threshold);
bool areEqual(double a, double b, double threshold);

#include "ArrayWrapper.h"
void TestArrayWrapper();
#include "ConvolutionTests.hpp"
#include "DelayEffectsTests.hpp"
#include "FilterTests.hpp"
#include "MathTests.hpp"
#include "SamplingTests.hpp"
#include "GraphManagerTests.hpp"
#include "MultichannelTests.hpp"

template <typename T>
void PrintVector(std::vector<T> & v)
{
    for (auto const & element : v) cout << element << endl;
}


int main(int argc, const char * argv[])
{
    TestConvolution();
    TestDelayEffects();
    TestFilters(); // needs tests for VLPF and VHPF
    TestMath();
    TestSampling();
    TestArrayWrapper();
    TestGraphManager();
    TestMultichannel();
    cout << "\nAll tests passed.\n" << endl;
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

void TestArrayWrapper()
{
    const float input[] = {1.0,2.0,3.0,4.0};
    ArrayWrapper aw;
    const double samplingRate = 48000;
    const size_t framesPerBuffer = 4;
    aw.PrepareToPlay( samplingRate, framesPerBuffer );
    aw.LoadArray( input, framesPerBuffer );

    auto output = aw.out();

    for(size_t i=0; i < output.size(); ++i)
    {
        assert( areEqual(output.at(i), input[i], THRESHOLD) );
    }
}

