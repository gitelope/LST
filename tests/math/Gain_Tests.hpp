
#ifndef Gain_Tests_hpp
#define Gain_Tests_hpp

#include "Gain.h"
#include "GraphManager.hpp"

void TestGain()
{
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    const auto correctOutput = std::vector<double>{5,10,15,20};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false);

    SharedSource gain = std::make_shared<Gain>(multiplier, tabPlay);

    GraphManager gm;
    gm.Schedule(gain);
    gm.PrepareToPlay(sampleRate, framesPerBuffer);

    gm.Render(0);
    const auto output = gm.out();
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
