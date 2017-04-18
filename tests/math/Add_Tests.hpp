
#ifndef Add_Tests_hpp
#define Add_Tests_hpp

#include "Add.h"
#include "Constant.h"

void TestAdd()
{
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);
    
    auto add = std::make_shared<Add>(A,B);
    A->PrepareToPlay(0, framesPerBuffer);
    B->PrepareToPlay(0, framesPerBuffer);
    add->PrepareToPlay(0, framesPerBuffer);

    add->Render(0);
    auto output = add->out();
    assert(areEqual(output, correctResult, THRESHOLD));
}

#endif
