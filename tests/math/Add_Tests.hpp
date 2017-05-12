
#ifndef Add_Tests_hpp
#define Add_Tests_hpp

#include "Add.h"
#include "Constant.h"
#include "GraphManager.hpp"

void TestAdd()
{
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);
    
    SharedSource add = std::make_shared<Add>(A,B);

    GraphManager gm;
    gm.Schedule(add);
    gm.PrepareToPlay(0, framesPerBuffer); // sample rate not important for this test.

    gm.Render(0);
    const auto output = gm.out();
    assert(areEqual(output, correctResult, THRESHOLD));
}

#endif
