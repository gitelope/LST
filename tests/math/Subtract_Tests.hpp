
#ifndef Subtract_Tests_hpp
#define Subtract_Tests_hpp

#include "Subtract.h"

void TestSubtract()
{
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer, a - b);
    
    auto difference = std::make_shared<Subtract>(A,B);
    difference->PrepareToPlay(NULL, framesPerBuffer);
    
    long long tick = 0;
    auto output = difference->out( tick++ * framesPerBuffer ); //no need to reset
    assert(areEqual(output, correctResult, THRESHOLD));
}

#endif
