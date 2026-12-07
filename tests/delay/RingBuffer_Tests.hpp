// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef RingBuffer_Tests_hpp
#define RingBuffer_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <algorithm> // for std::max()

void TestRingBuffer (TestLog & log, const double threshold)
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        // output from GraphManager will be empty by design.
        // MTD designed to be used in conjunction with Tap classes.
        // calling out(), however on GM gets most of the work done for us.
        graphManager.out();
        // grab output directly from ring buffer
        const double tapLengthInSamples = delayTime * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, input, threshold),"RingBuffer - no delay (original signal)");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();

        // grab output directly from ring buffer
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render (0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, input, threshold),"RingBuffer - no delay (original signal). using Source stream (with constant value 0) to set delay.");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from ring buffer
        const double tapLengthInSamples = delayTime * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"RingBuffer - 1-sample delay");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        graphManager.out();
        // grab output directly from ring buffer
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"RingBuffer - 1-sample delay provided by a Source (stream)");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime);

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from ring buffer
        const double tapLengthInSamples = delayTime * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"RingBuffer - fractional delay with linear interpolation");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from ring buffer
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render (0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"RingBuffer - fractional delay (driven by a Source). linear interpolation");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from ring buffer
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render (0, framesPerBuffer);
        const double tapLengthInSamples = delayTime.value() * sampleRate;

        ringBuffer.out (tapLengthInSamples, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold), "RingBuffer - constant fractional delay (driven by a Source). linear interpolation.");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(maxDelay);

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from ring buffer
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0, framesPerBuffer);
        ringBuffer.out(delayTime, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"RingBuffer - ramping integer delay (driven by a Source)");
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
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(maxDelay);

        GraphManager graphManager(ringBuffer);
        graphManager.PrepareToPlay(sampleRate, input.size());
        graphManager.out();
        // grab output directly from ring buffer
        delayTime.PrepareToPlay(sampleRate, framesPerBuffer);
        delayTime.Render(0, framesPerBuffer);

        ringBuffer.out(delayTime, output, framesPerBuffer);
        log.Record(areEqual(output, correctOutput, threshold),"RingBuffer - ramping fractional delay (driven by a Source and using linear interpolation)");
    }
}

#endif
