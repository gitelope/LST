
#ifndef ArrayWrapper_Tests_hpp
#define ArrayWrapper_Tests_hpp

#include "ArrayWrapper.h"

void TestArrayWrapper()
{
    // would be better to use random doubles.
    // also, could test for exact equality.
    const float input[] = {-1.054,3.11,-4.8,2.6};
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

#endif
