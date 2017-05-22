
#ifndef Delay_Tests_hpp
#define Delay_Tests_hpp

#include "Delay.h"
#include "GraphManager.hpp"

void TestDelay()
{
    //arbitrary. use same rate for SampleTable.
    const double sampleRate = 1;
    const size_t framesPerBuffer = 4;
    
    //delay input impulse by a sample
    const double delayTime = 1./sampleRate;
    auto impulse = std::vector<double>{1,0,0,0};
    const auto correctOutput = std::vector<double>{0,1,0,0};
    
    SampleTable table(impulse,sampleRate);
    TabPlay tabPlay(&table,false); //one shot
    Delay delay(delayTime,&tabPlay);

    GraphManager graphManager(&delay);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    auto const output = graphManager.out();

    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
