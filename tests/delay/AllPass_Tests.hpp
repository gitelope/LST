
#ifndef AllPass_Tests_hpp
#define AllPass_Tests_hpp

#include <delay/AllPass.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Constant.hpp>
#include "../helper_functions.hpp"

void TestAllPass (TestLog & log, const double threshold)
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
        const lst::Buffer input {8,1,9,2};

        const int framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::AllPass allPass(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold),"AllPass - original signal");
    }
    {
        // test impulse response with one sample delay
        const double delayTime = 1./sampleRate;
        const double feedbackGain = 0.5;

        // in theory, better to randomize
        const lst::Buffer input {1,0,0,0};
        const lst::Buffer correctOutput {-1/2.,3/4.,3/8.,3/16.};

        const int framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::AllPass allPass(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"AllPass - 1-sample delay");
    }
    {
        // test impulse response with 1.5 sample fractional delay (assuming linear interp)
        const double delayTime = 1.5/sampleRate;
        const double feedbackGain = 0.5;

        // in theory, better to randomize
        const lst::Buffer input {1,0,0,0};
        const lst::Buffer correctOutput {-1/2.,3/8.,15/32.,27/128.};

        const int framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::AllPass allPass(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"AllPass - fractional delay. linear interp.");
    }
}

#endif
