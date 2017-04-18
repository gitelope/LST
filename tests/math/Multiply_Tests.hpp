
#ifndef Multiply_Tests_hpp
#define Multiply_Tests_hpp

#include "Multiply.h"

void TestMultiply()
{
    auto a = std::vector<double>{1.,2.,3.,4.};
    auto b = std::vector<double>{5.,6.,7.,8.};
    auto correctOutput = std::vector<double>{5.,12.,21.,32.};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table1 = std::make_shared<SampleTable>(a,sampleRate);
    auto table2 = std::make_shared<SampleTable>(b,sampleRate);
    
    SharedSource tabPlay1 = std::make_shared<TabPlay>(table1,false);
    SharedSource tabPlay2 = std::make_shared<TabPlay>(table2,false);
    
    Multiply product(tabPlay1,tabPlay2);

    tabPlay1->PrepareToPlay(sampleRate,framesPerBuffer);
    tabPlay2->PrepareToPlay(sampleRate,framesPerBuffer);
    product.PrepareToPlay(sampleRate,framesPerBuffer);

    tabPlay1->Render(0);
    tabPlay2->Render(0);
    product.Render(0);
    auto output = product.out();
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
