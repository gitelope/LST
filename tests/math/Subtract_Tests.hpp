
#ifndef Subtract_Tests_hpp
#define Subtract_Tests_hpp

#include "Subtract.h"
#include "GraphManager.hpp"

void TestSubtract()
{
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer, a - b);
    
    SharedSource difference = std::make_shared<Subtract>(A,B);

    GraphManager gm;
    gm.Schedule(difference);
    gm.PrepareToPlay(0, framesPerBuffer);

    gm.Render(0);
    const auto output = gm.out(); //no need to reset
    assert(areEqual(output, correctResult, THRESHOLD));
}

#endif
