
#ifndef TestDelayEffects_hpp
#define TestDelayEffects_hpp

#include "Delay.h"

void TestDelayEffects();
void TestDelay();

void TestDelayEffects()
{
    TestDelay();
    std::cout << "passed - delay effects" << endl;
}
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
    
    delay->PrepareToPlay(sampleRate, framesPerBuffer);
    
    long long tick = 0;
    auto output = delay->out( tick++ * framesPerBuffer );
    assert(areEqual(output, correctOutput, THRESHOLD));
}
#endif
