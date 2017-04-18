
#ifndef Delay_Tests_hpp
#define Delay_Tests_hpp

#include "Delay.h"

void TestDelay()
{
    //arbitrary. use same rate for SampleTable.
    const double sampleRate = 1;
    const size_t framesPerBuffer = 4;
    
    //delay input impulse by a sample
    const double delayTime = 1./sampleRate;
    auto impulse = std::vector<double>{1,0,0,0};
    auto correctOutput = std::vector<double>{0,1,0,0};
    
    auto table = std::make_shared<SampleTable>(impulse,sampleRate);
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false); //one shot
    SharedSource delay
    = std::make_shared<Delay>(delayTime,tabPlay);
    
    tabPlay->PrepareToPlay(sampleRate, framesPerBuffer);
    delay->PrepareToPlay(sampleRate, framesPerBuffer);

    tabPlay->Render(0);
    delay->Render(0);
    auto const & output = delay->out();
    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
