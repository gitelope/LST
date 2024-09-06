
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

        Buffer input {8,6,7,5,3,0,9};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(mtd);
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
        Constant delayTime(0);

        Buffer input {8,6,7,5,3,0,9};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(mtd);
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
        const Buffer input {5,4,3,2,1};
        const Buffer correctOutput {0,5,4,3,2};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - 1-sample delay");
    }
    {
        // constant single-sample delay provided by a Source
        Constant delayTime(1./sampleRate);
        const Buffer input {5,4,3,2,1};
        const Buffer correctOutput {0,5,4,3,2};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(mtd);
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
        const Buffer input {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {2.5,4.5,3.5,2.5,1.5};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(mtd);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from multi-tap delay
        const double tapLengthInSamples = delayTime * sampleRate;

        mtd.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"MultiTapDelay - fractional delay with linear interpolation");
    }
    {
        // constant fractional delay (driven by a Source) with linear interpolation
        Constant delayTime(0.5/sampleRate);
        const Buffer input {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {2.5,4.5,3.5,2.5,1.5};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(mtd);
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
        Constant delayTime(0.75/sampleRate);
        const Buffer input {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {1.25,4.75,3.75,2.75,1.75};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(mtd);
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
        const Buffer delayRamp
        {
            4./sampleRate,
            3./sampleRate,
            2./sampleRate,
            1./sampleRate,
            0./sampleRate
        };
        const double maxDelay = *std::max_element (delayRamp.begin(), delayRamp.end());

        LookupTable delayTable(delayRamp,InterpolationStrategy::linear);
        TabPlay delayTime(delayTable,false/*one-shot*/);
        const Buffer input {5,4,3,2,1};

        const Buffer correctOutput {0,0,5,3,1};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);

        GraphManager graphManager(mtd);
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
        const Buffer delayRamp
        {
            4.5/sampleRate,
            3.5/sampleRate,
            2.5/sampleRate,
            1.5/sampleRate,
            0.5/sampleRate
        };
        const double maxDelay = *std::max_element (delayRamp.begin(), delayRamp.end());

        LookupTable delayTable(delayRamp,InterpolationStrategy::linear);
        TabPlay delayTime(delayTable,false/*one-shot*/);
        const Buffer input {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {0,0,2.5,3.5,1.5};

        const int framesPerBuffer = input.size();
        Buffer output (framesPerBuffer);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);

        GraphManager graphManager(mtd);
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
