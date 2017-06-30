
#ifndef AllPass_Tests_hpp
#define AllPass_Tests_hpp

#include "AllPass.h"
#include "GraphManager.hpp"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Constant.h"

void TestAllPass()
{
    // arbitrary choice
    const double sampleRate = 48000;
    {
        // pass-through
        // (one sample delay, which is the minimum)
        // (since gain = 0, delay time)
        // (is not important)
        const double delayTime = 1./sampleRate;
        const double feedbackGain = -1;
        
        // in theory, better to randomize
        const std::vector<double> input
        {8,1,9,2};
        
        const size_t framesPerBuffer = input.size();
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        AllPass allPass(delayTime,feedbackGain,&tabPlay);
        
        GraphManager graphManager(&allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        auto const output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
    }
    {
        // test impulse response with one sample delay
        const double delayTime = 1./sampleRate;
        const double feedbackGain = 0.5;
        
        // in theory, better to randomize
        const std::vector<double> input
        {1,0,0,0};
        const std::vector<double> correctOutput
        {-1/2.,3/4.,3/8.,3/16.};
        
        const size_t framesPerBuffer = input.size();
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        AllPass allPass(delayTime,feedbackGain,&tabPlay);
        
        GraphManager graphManager(&allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        auto const output = graphManager.out();
        assert(areEqual(correctOutput, output, THRESHOLD));
    }
    {
        // test impulse response with 1.5 sample fractional delay (assuming linear interp)
        const double delayTime = 1.5/sampleRate;
        const double feedbackGain = 0.5;
        
        // in theory, better to randomize
        const std::vector<double> input
        {1,0,0,0};
        const std::vector<double> correctOutput
        {-1/2.,3/8.,15/32.,27/128.};
        
        const size_t framesPerBuffer = input.size();
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        AllPass allPass(delayTime,feedbackGain,&tabPlay);
        
        GraphManager graphManager(&allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        auto const output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif
