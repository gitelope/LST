
#ifndef Multiply_Tests_hpp
#define Multiply_Tests_hpp

#include "LookupTable.hpp"
#include "TabPlay.h"
#include "Multiply.h"
#include "GraphManager.hpp"

void TestMultiply(TestLog & log)
{
    auto a = std::vector<double>{1.,2.,3.,4.};
    auto b = std::vector<double>{5.,6.,7.,8.};
    const auto correctOutput = std::vector<double>{5.,12.,21.,32.};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = 4;
    
    LookupTable table1(a, InterpolationStrategy::linear);
    LookupTable table2(b, InterpolationStrategy::linear);
    
    TabPlay tabPlay1(&table1,false);
    TabPlay tabPlay2(&table2,false);

    Multiply product(&tabPlay1, &tabPlay2);

    GraphManager graphManager(&product);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();
    
    log.Record(areEqual(output, correctOutput, THRESHOLD),"Multiply");
}

#endif
