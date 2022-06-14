
#ifndef CombFilter_Tests_hpp
#define CombFilter_Tests_hpp

#include <delay/CombFilter.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Constant.hpp>
#include "../helper_functions.hpp"

void TestCombFilter (TestLog & log, const double threshold)
{
    // arbitrary choice
    const double sampleRate = 48000;
    {
        // pass-through
        // (arbitrary one sample delay, which is the minimum)
        // (since gain = 0, delay time is not important)
        const double delayTime = 1./sampleRate;
        const double feedbackGain = 0;

        // in theory, better to randomize
        const std::vector<double> input
        {8,1,9,2};
        
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::CombFilter combFilter(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        auto const output = graphManager.out();

        log.Record(areEqual(output, input, threshold),"CombFilter - original signal");
    }
    {
        // loop (3 times) without decay
        // integer sample delay
        const std::vector<double> input{1,2,3};
        const size_t framesPerBuffer = input.size();

        const std::vector<double> correctOutput
        {1,2,3, 1,2,3, 1,2,3};
        const unsigned int buffers = 3;

        const double delayTime = framesPerBuffer/sampleRate;
        const double feedbackGain = 1.;

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::CombFilter combFilter(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        for(unsigned int i=0; i<buffers-1; ++i)
        {
            auto const newOutput = graphManager.out();
            output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        }
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - loop without decay");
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
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::CombFilter combFilter(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        auto const output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - fractional delay. linear interp.");
    }
    {
        // decaying echoes
        const double feedbackGain = 0.5;
        const std::vector<double> input
        {12,8,4,0};
        const size_t framesPerBuffer = input.size();

        const std::vector<double> correctOutput
        {12,8,4,0,  6,4,2,0,  3,2,1,0};
        const unsigned int buffers = 3;

        const double delayTime = framesPerBuffer/sampleRate;

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::CombFilter combFilter(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        for(unsigned int i=0; i<buffers-1; ++i)
        {
            auto const newOutput = graphManager.out();
            output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        }
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - exponentially decaying echoes");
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
        const std::vector<double> correctOutput
        {1,1/2.,1/4.,1/8.,   1/16.,1/32.,1/64.,1/128.};
        
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::CombFilter combFilter(delayTime,feedbackGain,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const output2 = graphManager.out();
        output.insert(std::end(output),std::begin(output2),std::end(output2));
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - exponentially decaying impluse with 1-sample delay");
    }
}

#endif
