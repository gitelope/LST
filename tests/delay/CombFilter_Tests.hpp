
#ifndef CombFilter_Tests_hpp
#define CombFilter_Tests_hpp

#include "CombFilter.h"
#include "GraphManager.hpp"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Constant.h"

void TestCombFilter()
{
    // arbitrary choice
    const double sampleRate = 48000;
    /*
    {
        // pass-through
        const double delayTime = 0;
        const double feedbackGain = 0;

        auto input = std::vector<double>
        {1,0,0,0};
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,&tabPlay);

        GraphManager graphManager(&combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        auto const output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
    }
     */
    {
        // infinite repeat, i.e. no decay
        // integer sample delay
        auto input = std::vector<double>
        {1,2,3};
        const size_t framesPerBuffer = input.size();

        const double delayTime = framesPerBuffer/sampleRate;
        const double feedbackGain = 1.;

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,&tabPlay);

        GraphManager graphManager(&combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto const output = graphManager.out();
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            auto const output = graphManager.out();
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            auto const output = graphManager.out();
            assert(areEqual(output, input, THRESHOLD));
        }
    }
    {
        // delay input impulse by fractional amount.
        // assumes linear interpolation is used.
        const double delayTime = 0.5/sampleRate;
        
        auto input = std::vector<double>
        {1,0,0,0};
        const auto correctOutput = std::vector<double>
        {0.5,0.5,0,0};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        Delay delay(delayTime,&tabPlay);
        
        GraphManager graphManager(&delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());
        auto const output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif
