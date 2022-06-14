
#ifndef Subtract_Tests_hpp
#define Subtract_Tests_hpp

#include <math/Subtract.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestSubtract (TestLog & log, const double threshold)
{
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    lst::Constant A(a);
    lst::Constant B(b);

    const auto correctResult = std::vector<double>(framesPerBuffer, a - b);

    lst::Subtract difference(A,B);

    lst::GraphManager graphManager(difference);
    graphManager.PrepareToPlay(0, framesPerBuffer);

    const auto output = graphManager.out(); //no need to reset
    log.Record(areEqual(output, correctResult, threshold),"Subtract");
}

#endif
