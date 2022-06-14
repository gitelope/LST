
#ifndef Constant_Tests_hpp
#define Constant_Tests_hpp

#include <math/Constant.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestConstant (TestLog & log, const double threshold)
{
    //Since Constant is always a leaf node (no input) only output,
    //there is no need to test feedback. Also, no streaming (variable)
    //input parameters.
    
    //pick randomly instead
    const double a = -212128798.987987;
    
    const size_t framesPerBuffer = 128;
    auto correctResult = std::vector<double>(framesPerBuffer,a);

    lst::Constant constant(a);

    lst::GraphManager graphManager(constant);
    graphManager.PrepareToPlay(0, framesPerBuffer);

    const auto output = graphManager.out();

    log.Record(areEqual(output, correctResult, threshold),"Constant");
}

#endif
