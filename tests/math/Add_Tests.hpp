
#ifndef Add_Tests_hpp
#define Add_Tests_hpp

#include <math/Add.hpp>
#include <math/Constant.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestAdd (TestLog & log, const double threshold)
{
    
    // draw randomly instead
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    lst::Constant A(a);
    lst::Constant B(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);

    lst::Add add(A,B);

    lst::GraphManager graphManager(add);
    graphManager.PrepareToPlay(0, framesPerBuffer); // sample rate not important for this test.

    const auto output = graphManager.out();
    log.Record(areEqual(output, correctResult, threshold), "Add");
}

#endif
