
#ifndef MultiTapDelay_Tests_hpp
#define MultiTapDelay_Tests_hpp

#include <delay/MultiTapDelay.hpp>
#include <sampling/LookupTable.hpp>
#include <math/Constant.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include <algorithm> // for std::max()
#include "../helper_functions.hpp"

void TestMultiTapDelay (TestLog & log, const double threshold)
{
    // arbitrary choice
    const double sampleRate = 48000;
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;

        auto input = std::vector<double>
        {8,6,7,5,3,0,9};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        // output from GraphManager will be empty by design.
        // MTD designed to be used in conjunction with Tap classes.
        // calling out(), however on GM gets most of the work done for us.
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, input, threshold),"MultiTapDelay - no delay (original signal)");
    }
    {
        // 0 delay again.
        // This time, using a Source to supply a (constant) buffer of delay times instead of supplying a scalar.
        lst::Constant delayTime(0);

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();

        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render (0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, input, threshold),"MultiTapDelay - no delay (original signal). using Source stream (with constant value 0) to set delay.");
    }
    {
        // single-sample delay
        const double delayTime = 1./sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
    
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - 1-sample delay");
    }
    {
        // constant single-sample delay provided by a Source
        lst::Constant delayTime(1./sampleRate);
        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - 1-sample delay provided by a Source (stream)");
    }
    {
        // fractional delay with linear interpolation
        const double delayTime = 0.5/sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - fractional delay with linear interpolation");
    }
    {
        // constant fractional delay (driven by a Source) with linear interpolation
        lst::Constant delayTime(0.5/sampleRate);
        auto input = std::vector<double>
        {5,4,3,2,1};
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        
        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render (0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - fractional delay (driven by a Source). linear interpolation");
    }
    {
        // constant fractional delay (driven by a Source) with linear interpolation
        lst::Constant delayTime(0.75/sampleRate);
        auto input = std::vector<double>
        {5,4,3,2,1};
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {1.25,4.75,3.75,2.75,1.75};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        
        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render (0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold), "MultiTapDelay - constant fractional delay (driven by a Source). linear interpolation.");
    }
    {
        // ramping delay (driven by a Source)
        auto delayRamp = std::vector<double>
        {
            4./sampleRate,
            3./sampleRate,
            2./sampleRate,
            1./sampleRate,
            0./sampleRate
        };
        const double maxDelay = *std::max_element(begin(delayRamp),end(delayRamp));

        lst::LookupTable delayTable(delayRamp,lst::InterpolationStrategy::linear);
        lst::TabPlay delayTime(delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};

        auto correctOutput = std::vector<double>
        {0,0,5,3,1};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        
        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0, framesPerBuffer);
        mtd.out(delayTime, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - ramping integer delay (driven by a Source)");
    }
    {
        // ramping fractional delay (driven by a Source and using linear interpolation)
        auto delayRamp = std::vector<double>
        {
            4.5/sampleRate,
            3.5/sampleRate,
            2.5/sampleRate,
            1.5/sampleRate,
            0.5/sampleRate
        };
        const double maxDelay = *std::max_element(begin(delayRamp),end(delayRamp));
        
        lst::LookupTable delayTable(delayRamp,lst::InterpolationStrategy::linear);
        lst::TabPlay delayTime(delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,2.5,3.5,1.5};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        
        lst::GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0, framesPerBuffer);
        
        mtd.out(delayTime, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - ramping fractional delay (driven by a Source and using linear interpolation)");
    }
}

#endif
