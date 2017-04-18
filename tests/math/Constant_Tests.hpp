
#ifndef Constant_Tests_hpp
#define Constant_Tests_hpp

#include "Constant.h"

void TestConstant()
{
    //Since Constant is always a leaf node (no input) only output,
    //there is no need to test feedback. Also, no streaming (variable)
    //input parameters.
    
    //pick randomly instead
    const double a = -212128798.987987;
    
    const size_t framesPerBuffer = 128;
    auto correctResult = std::vector<double>(framesPerBuffer,a);
    auto incorrectResult = std::vector<double>(framesPerBuffer,a*2);
    
    SharedSource constant = std::make_shared<Constant>(a);
    constant->PrepareToPlay(NULL, framesPerBuffer);

    constant->Render(0);
    const auto output = constant->out();

    assert(areEqual(output, correctResult, THRESHOLD));
    assert(!areEqual(output, incorrectResult, THRESHOLD));
}

#endif
