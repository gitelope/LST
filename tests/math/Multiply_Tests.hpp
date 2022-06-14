
#ifndef Multiply_Tests_hpp
#define Multiply_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Multiply.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestMultiply (TestLog & log, const double threshold)
{
    auto a = std::vector<double>{1.,2.,3.,4.};
    auto b = std::vector<double>{5.,6.,7.,8.};
    const auto correctOutput = std::vector<double>{5.,12.,21.,32.};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = 4;
    
    lst::LookupTable table1(a, lst::InterpolationStrategy::linear);
    lst::LookupTable table2(b, lst::InterpolationStrategy::linear);
    
    lst::TabPlay tabPlay1(table1,false);
    lst::TabPlay tabPlay2(table2,false);

    lst::Multiply product(tabPlay1, tabPlay2);

    lst::GraphManager graphManager(product);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();
    
    log.Record(areEqual(output, correctOutput, threshold),"Multiply");
}

#endif
