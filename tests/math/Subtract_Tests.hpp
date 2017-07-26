
#ifndef Subtract_Tests_hpp
#define Subtract_Tests_hpp

#include "Subtract.h"
#include "GraphManager.hpp"

void TestSubtract(TestLog & log)
{
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    Constant A(a);
    Constant B(b);

    auto correctResult = std::vector<double>(framesPerBuffer, a - b);

    Subtract difference(&A,&B);

    GraphManager graphManager(&difference);
    graphManager.PrepareToPlay(0, framesPerBuffer);

    const auto output = graphManager.out(); //no need to reset
    log.Record(areEqual(output, correctResult, THRESHOLD),"Subtract");
}

#endif
