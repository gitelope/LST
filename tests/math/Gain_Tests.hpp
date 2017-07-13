
#ifndef Gain_Tests_hpp
#define Gain_Tests_hpp

#include "Gain.h"
#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestGain()
{
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    const auto correctOutput = std::vector<double>{5,10,15,20};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = 4;
    
    LookupTableNew table(a);
    TabPlay tabPlay(&table,false);
    Gain gain(multiplier, &tabPlay);

    GraphManager graphManager(&gain);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
