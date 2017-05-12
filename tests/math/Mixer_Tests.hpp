
#ifndef Mixer_Tests_hpp
#define Mixer_Tests_hpp

#include "Mixer.h"
#include "GraphManager.hpp"

void TestMixer()
{
    const auto gains = std::vector<double>{2,3,4};
    const auto inputs = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12}
    };
    
    const auto correctOutput = std::vector<double>{53,62,71,80};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    SharedMixer mixer;
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
        mixer->AddSource(tabPlayer,gains[i]);
    }

    GraphManager gm;
    gm.Schedule(SharedSource(mixer));
    gm.PrepareToPlay(sampleRate,framesPerBuffer);

    gm.Render(0);
    const auto output = gm.out();
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
