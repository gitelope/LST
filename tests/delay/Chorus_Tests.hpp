// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Chorus_Tests_hpp
#define Chorus_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/Chorus.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestChorus (TestLog & log, const double threshold)
{
    const int wavetableSize = 16384;
    const double sampleRate = 48000;
    {
        // pass-through
        const double dryGain = 0;
        const double tapGain = 1;
        const double baseDelay = 0;
        const double depth = 0;
        const double frequency = 0;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        Chorus chorus(tabPlay, dryGain, wavetableSize, InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);
        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "Chorus - original signal");
    }
    {
        // single-sample delay
        const double dryGain = 0;
        const double tapGain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0;
        const double frequency = 0;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,8,6,7,5,3,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        Chorus chorus(tabPlay, dryGain, wavetableSize, InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);
        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "Chorus - constant single-sample delay");

    }
    {
        // fractional delay
        const double dryGain = 0;
        const double tapGain  = 1;
        const double baseDelay = 0.75/sampleRate;
        const double depth = 0;
        const double frequency = 0;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        Chorus chorus(tabPlay, dryGain, wavetableSize, InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);
        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "Chorus - constant fractional delay");

    }
    {
        // offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double dryGain = 0;
        const double tapGain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const Buffer correctOutput {0,0,7,5,5,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        Chorus chorus(tabPlay,dryGain, wavetableSize, InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "Chorus - offset sine delay");

    }
    {
        // fractional offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double dryGain = 0;
        const double tapGain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5

        const Buffer correctOutput {0,4,7,5.5, 5,4.5,3,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        Chorus chorus(tabPlay, dryGain, wavetableSize, InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "Chorus - fractional offset sine delay");

    }
    {
        // 5 taps at once. setting master gain.

        const double dryGain = 2;
        const double tapGain = 2;
        const Buffer input {8,6,7,5, 3,0,9,1};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        Chorus chorus(tabPlay, dryGain, wavetableSize, InterpolationStrategy::linear);

        // gain, base delay, depth, frequency

        // dry
        // 8,6,7,5,3,0,9,1

        // 1-sample delay
        // 0,8,6,7,5,3,0,9
        chorus.CreateNewTap(tapGain,1./sampleRate,0.,0.);
        // fractional delay (0.75 samples)
        // 2.,7.5,6.25,6.5, 4.5,2.25,2.25,7
        chorus.CreateNewTap(tapGain, 0.75/sampleRate, 0, 0);
        // offset sine delay
        // (delay in samples: 1,2,1,0, 1,2,1,0)
        // 0,0,6,5, 5,5,0,1
        chorus.CreateNewTap(tapGain, 1./sampleRate, 1./sampleRate, 2.*sampleRate/framesPerBuffer);
        // fractional offset sine delay
        // (delay in samples
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 0,  4,  6,  6,   5,  4,  0,  5
        chorus.CreateNewTap(tapGain, 1./sampleRate, 0.5/sampleRate, 2.*sampleRate/framesPerBuffer);

        // correct output
        //
        //   8,  6,   7,    5,    3,   0,    9,    1
        // + 0,  8,   6,    7,    5,   3,    0,    9
        // + 2,  7.5, 6.25, 6.5,  4.5, 2.25, 2.25, 7
        // + 0,  0,   6,    5,    5,   5,    0,    1
        // + 0,  4,   6,    6,    5,   4,    0,    5
        // -----------------------------------------
        //  10  25.5 31.25 29.5  22.5 14.25 11.25 23

        // x2
        // 20 51 62.5 59 45 28.5 22.5 46
        const Buffer correctOutput {20, 51, 62.5, 59, 45, 28.5, 22.5, 46};
        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "Chorus - 5 taps at once + setting master gain");
    }
}

#endif
