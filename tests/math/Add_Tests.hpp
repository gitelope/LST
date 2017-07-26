
#ifndef Add_Tests_hpp
#define Add_Tests_hpp

#include "Add.h"
#include "Constant.h"
#include "GraphManager.hpp"

void TestAdd(TestLog & log)
{
    
    // draw randomly instead
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    Constant A(a);
    Constant B(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);

    Add add(&A, &B);

    GraphManager graphManager(&add);
    graphManager.PrepareToPlay(0, framesPerBuffer); // sample rate not important for this test.

    const auto output = graphManager.out();
    log.Record(areEqual(output, correctResult, THRESHOLD), "Add");
}

#endif
