
#ifndef ArrayWrapper_Tests_hpp
#define ArrayWrapper_Tests_hpp

#include <misc/ArrayWrapper.hpp>
#include "../helper_functions.hpp"

void TestArrayWrapper (TestLog & log, const double threshold)
{
    // would be better to use random doubles.
    // also, could test for exact equality.

    const double input[] = {-1.054,3.11,-4.8,2.6};
    const size_t inputLength = 4;
    const std::vector<double> inputVector(input,input+inputLength);

    lst::ArrayWrapper aw;
    const double samplingRate = 48000;
    const size_t framesPerBuffer = 4;
    aw.PrepareToPlay( samplingRate, framesPerBuffer );
    aw.LoadArray( input, framesPerBuffer );

    auto output = aw.out();

    log.Record(areEqual(output,inputVector,threshold),"ArrayWrapper");
}

#endif
