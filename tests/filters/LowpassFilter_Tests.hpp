
#ifndef LowpassFilter_Tests_hpp
#define LowpassFilter_Tests_hpp

#include "LowpassFilter.h"
#include "GraphManager.hpp"

void TestLowpassFilter()
{
    /*
     
     worked out in Matlab:
     
     f = 0.1592 = 1/(2*pi)
     RC = 1
     sr = 1
     alpha = 0.5000
     x = 0    32    64    96    64    32
     y = 0    16    40    68    66    49
     fpb = 3
     buffers = 2
     
     */
    
    const double gain = 1.0;
    const double frequency = 1./(2.*M_PI);
    const size_t framesPerBuffer = 3;
    const double sampleRate = 1; //samples per second
    
    auto input = std::vector<double>{0, 32, 64, 96, 64, 32};
    const auto correctOutput = std::vector<double>{0, 16, 40, 68, 66, 49};
    
    auto table = std::make_shared<SampleTable>(input,sampleRate);
    SharedSource inputTable = std::make_shared<TabPlay>(table,false);

    SharedSource lpf = std::make_shared<LowpassFilter>(frequency,gain,inputTable);

    GraphManager gm;
    gm.Schedule(lpf);
    gm.PrepareToPlay(sampleRate, framesPerBuffer);

    //test handling of history by requesting more than one buffer
    gm.Render(0);
    auto out = gm.out();

    gm.Render(0);
    const auto out2 = gm.out();

    //concatenate output buffers
    out.insert( out.end(), out2.begin(), out2.end() );
    
    if( out != correctOutput)
    {
        for( auto const & eachSample : out)
        {
            cout << eachSample << " ";
        }
        cout << endl;
        for( auto const & eachSample : correctOutput)
        {
            cout << eachSample << " ";
        }
        cout << endl;
    }
    
    assert(areEqual(out, correctOutput, THRESHOLD));
}

#endif
