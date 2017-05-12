
#ifndef VariableMixer_Tests_h
#define VariableMixer_Tests_h

#include "VariableMixer.h"
#include "GraphManager.hpp"

void TestVariableMixer()
{
    const auto gains = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {2,4,6,8},
        {1,3,5,7}
    };
    const auto inputs = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12}
    };
    //   1   4   9  16
    //+ 10  24  42  64
    //+  9  30  55  84
    //= 20  58 106 164
    const auto correctOutput = std::vector<double>{20,58,106,164};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto mixer = std::make_shared<VariableMixer>();
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto gain = std::make_shared<SampleTable>(gains[i],sampleRate);
        SharedSource gainPlayer = std::make_shared<TabPlay>(gain,false);
        
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
        
        mixer->AddSource(tabPlayer,gainPlayer);
    }

    GraphManager gm;
    gm.Schedule(SharedSource(mixer));
    gm.PrepareToPlay(sampleRate,framesPerBuffer);

    gm.Render(0);
    const auto output = gm.out();

    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
