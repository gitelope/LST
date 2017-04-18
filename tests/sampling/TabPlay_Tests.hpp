
#ifndef TabPlay_Tests_hpp
#define TabPlay_Tests_hpp

#include "TabPlay.h"

void TestTabPlay()
{
    auto a = std::vector<double>{1,2,3,4};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = a.size();
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    {
        //one shot (so zeros after table runs out)
        auto correctOutput = std::vector<double>{1,2,3,4,0,0,0,0};
        const bool repeat = false; //one shot
        TabPlay tabPlay(table,repeat);
        
        tabPlay.PrepareToPlay(sampleRate,framesPerBuffer);
        
        tabPlay.Render(0);
        auto output = tabPlay.out();
        tabPlay.Render(0);
        auto output2 = tabPlay.out();
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        //looping so plays twice
        auto correctOutput = std::vector<double>{1,2,3,4,1,2,3,4};
        const bool repeat = true; // looping on
        TabPlay tabPlay(table,repeat);
        
        tabPlay.PrepareToPlay(sampleRate,framesPerBuffer);

        tabPlay.Render(0);
        auto output = tabPlay.out();
        tabPlay.Render(0);
        auto output2 = tabPlay.out();
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    
}

#endif
