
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
    {
        // pass-through
        // (one sample delay, which is the minimum)
        // (since gain = 0, delay time)
        // (is not important)
        const double delayTime = 1./sampleRate;
        const double feedbackGain = 0;

        // in theory, better to randomize
        const std::vector<double> input
        {8,1,9,2};
        
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,&tabPlay);

        GraphManager graphManager(&combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        auto const output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
    }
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
        const double delayTime = 1.5/sampleRate;
        const double feedbackGain = 1.;

        // y[n] = x[n] + y[n-1.5]

        auto input = std::vector<double>
        {1,0,0,0};
        const auto correctOutput = std::vector<double>
        {1,0.5,0.75,0.625};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,&tabPlay);
        
        GraphManager graphManager(&combFilter);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());
        auto const output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // decaying echoes
        const double feedbackGain = 0.5;
        const std::vector<double> input
        {12,8,4,0};

        const std::vector<double> output1
        {12,8,4,0};
        const std::vector<double> output2
        {6,4,2,0};
        const std::vector<double> output3
        {3,2,1,0};

        const size_t framesPerBuffer = input.size();
        
        const double delayTime = framesPerBuffer/sampleRate;
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,&tabPlay);
        
        GraphManager graphManager(&combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto const output = graphManager.out();
            assert(areEqual(output, output1, THRESHOLD));
        }
        {
            auto const output = graphManager.out();
            assert(areEqual(output, output2, THRESHOLD));
        }
        {
            auto const output = graphManager.out();
            assert(areEqual(output, output3, THRESHOLD));
        }
    }
    {
        // single-sample delay of an impulse
        // (exponential decay curve)
        // one sample is the minimum delay amount
        // possible
        const double feedbackGain = 0.5;
        const double delayTime = 1./sampleRate;

        const std::vector<double> input
        {1,0,0,0};
        const std::vector<double> output1
        {1, 1/2., 1/4., 1/8.};
        const std::vector<double> output2
        {1/16., 1/32., 1/64., 1/128.};
        
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,&tabPlay);
        
        GraphManager graphManager(&combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto const output = graphManager.out();
            assert(areEqual(output, output1, THRESHOLD));
        }
        {
            auto const output = graphManager.out();
            assert(areEqual(output, output2, THRESHOLD));
        }
    }
}

#endif
