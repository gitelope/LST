// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef QuadChorusTests_hpp
#define QuadChorusTests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/QuadChorus.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestQuadChorus (TestLog & log, const double threshold)
{
    const int wavetableSize = 16384;
    const double sampleRate = 48000;
    {
        // pass-through, all wet
        const double gain = 1.;
        const double baseDelay = 0;
        const double depth = 0;
        const double frequency = 0;
        const double wetDryMix = 1.;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), input, threshold), "QuadChorus - original signal (mix all wet)");
    }
    {
        // pass-through, all dry
        const double gain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 0;
        const double wetDryMix = 0;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), input, threshold), "QuadChorus - original signal (mix all dry)");
    }
    {
        // single-sample delay
        const double gain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0;
        const double frequency = 0;
        const double wetDryMix = 1.;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,8,6,7,5,3,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "QuadChorus - single-sample delay");

    }
    {
        // fractional delay
        const double gain  = 1.;
        const double baseDelay = 0.75/sampleRate;
        const double depth = 0;
        const double frequency = 0;
        const double wetDryMix = 1.;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "QuadChorus - fractional delay");

    }
    {
        // offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double gain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        const double wetDryMix = 1.;

        // delay (in samples)
        // 1,2,1,0,1,2,1,0
        // 1,0,1,2,1,0,1,2
        // 2,1,0,1,2,1,0,1
        // 0,1,2,1,0,1,2,1

        // 0, 0, 7, 5, 5, 5, 3, 1
        // 0, 7, 7, 7, 5, 3, 3, 3
        // 0, 8, 6, 6, 6, 4, 2, 2
        // 8, 8, 8, 6, 4, 4, 4, 2
        //-----------------------
        // 8,23,28,24,20,16,12, 8

        // /4
        // 2,5.75,7,6,5,4,3,2

        const Buffer correctOutput {2,5.75,7,6,5,4,3,2};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "QuadChorus - offset sine delay");

    }
    {
        // fractional offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double gain = 4.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        const double wetDryMix = 1.;

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 1.0,0.5,1.0,1.5, 1.0,0.5,1.0,1.5
        // 1.5,1.0,0.5,1.0, 1.5,1.0,0.5,1.0
        // 0.5,1.0,1.5,1.0, 0.5,1.0,1.5,1.0

        //   0,   4,   7, 5.5,   5, 4.5,   3, 1.5
        //   0, 7.5,   7, 6.5,   5, 3.5,   3, 2.5
        //   0,   8, 6.5,   6, 5.5,   4, 2.5,   2
        //   4,   8, 7.5,   6, 4.5,   4, 3.5,   2
        //---------------------------------------
        //   4,27.5, 28,   24,  20,  16,  12,   8
        const Buffer correctOutput {4,27.5,28,24,20,16,12,8};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "QuadChorus - fractional offset sine delay");

    }
    {
        // fractional offset sine delay
        // plus dry signal
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double gain = 8.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        const double wetDryMix = 0.5;

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 1.0,0.5,1.0,1.5, 1.0,0.5,1.0,1.5
        // 1.5,1.0,0.5,1.0, 1.5,1.0,0.5,1.0
        // 0.5,1.0,1.5,1.0, 0.5,1.0,1.5,1.0

        //   0,   4,   7, 5.5,   5, 4.5,   3, 1.5
        //   0, 7.5,   7, 6.5,   5, 3.5,   3, 2.5
        //   0,   8, 6.5,   6, 5.5,   4, 2.5,   2
        //   4,   8, 7.5,   6, 4.5,   4, 3.5,   2
        //---------------------------------------
        //   4,27.5,  28,  24,  20,  16,  12,   8

        //+ 32,  28,  24,  20,  16,  12,   8,   4
        //---------------------------------------
        //  36,55.5,  52,  44,  36,  28,  20,  12
        const Buffer correctOutput {36,55.5,52,44,  36,28,20,12};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, InterpolationStrategy::linear);

        //LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        //GenerateWavetable(WaveShape::SINE,sineTable);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "QuadChorus - fractional offset sine delay plus dry signal");
    }
}

#endif
