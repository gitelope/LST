
#ifndef TabPlay_Tests_hpp
#define TabPlay_Tests_hpp

#include "TabPlay.h"
#include "GraphManager.hpp"

void TestTabPlay()
{
    auto a = std::vector<double>{1,2,3,4};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = a.size();
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    {
        //one shot (so zeros after table runs out)
        const auto correctOutput = std::vector<double>{1,2,3,4,0,0,0,0};
        const bool repeat = false; //one shot
        SharedSource tabPlay = std::make_shared<TabPlay>(table,repeat);

        GraphManager gm;
        gm.Schedule(tabPlay);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        gm.Render(0);
        auto output = gm.out();
        gm.Render(0);
        const auto output2 = gm.out();
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        //looping so plays twice
        const auto correctOutput = std::vector<double>{1,2,3,4,1,2,3,4};
        const bool repeat = true; // looping on
        SharedSource tabPlay = std::make_shared<TabPlay>(table,repeat);
        
        GraphManager gm;
        gm.Schedule(tabPlay);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);
        
        gm.Render(0);
        auto output = gm.out();
        gm.Render(0);
        const auto output2 = gm.out();
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    
}

#endif
