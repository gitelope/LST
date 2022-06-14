
#ifndef Gain_Tests_hpp
#define Gain_Tests_hpp

#include <math/Gain.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestGain (TestLog & log, const double threshold)
{
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    const auto correctOutput = std::vector<double>{5,10,15,20};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = 4;
    
    lst::LookupTable table(a, lst::InterpolationStrategy::linear);
    lst::TabPlay tabPlay(table,false);
    lst::Gain gain(multiplier, tabPlay);

    lst::GraphManager graphManager(gain);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();
    
    log.Record(areEqual(output, correctOutput, threshold),"Gain");
}

#endif
