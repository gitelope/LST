
#ifndef VariableMixer_Tests_h
#define VariableMixer_Tests_h

#include "VariableMixer.h"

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
    auto correctOutput = std::vector<double>{20,58,106,164};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    VariableMixer mixer;
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto gain = std::make_shared<SampleTable>(gains[i],sampleRate);
        SharedSource gainPlayer = std::make_shared<TabPlay>(gain,false);
        
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
        
        mixer.AddSource(tabPlayer,gainPlayer);
    }
    
    mixer.PrepareToPlay(sampleRate,framesPerBuffer);
    // need to call PrepareToPlay and Render on Sources of mixer's subtrees
    
    mixer.Render(0);
    auto output = mixer.out();
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
