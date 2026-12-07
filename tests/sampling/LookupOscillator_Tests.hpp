// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LookupOscillator_Tests_hpp
#define LookupOscillator_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>

void TestLookupOscillator (TestLog & log, const double threshold)
{
    {
        // original signal
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "LookupOscillator - original signal");
    }
    {
        // test gain
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 2.3;
        const double sampleRate = 1;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), input * gain, threshold), "LookupOscillator - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        LookupTable inputTable(input, originalSampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - original playback speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const Buffer input {0,3,6,9,12};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,4,8,12,1};

        const double gain = 1;
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        LookupTable inputTable(input, originalSampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - original playback speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,5,10,15,0};

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,1.25*inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - faster playback at orignal sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,0.6*inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {20,15,10,5,0};

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,-1*inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - backwards playback at orignal sample rate.");
    }
    {
        // backwards (-1x) playback at orignal sample rate
        // followed by buffer at 2x playback speed
        // and buffer at -3x
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput1
        {20,15,10,5,0}; // -1x
        const Buffer correctOutput2
        {0,10,20,5,15}; //  2x
        const Buffer correctOutput3
        {20,5,15,0,10}; // -3x

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);

        bool result = true;
        // -1x (backwards, original speed)
        {
            LookupOscillator loscil(gain,-1*inputTable.freq(),inputTable);
            GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            if(!areEqual(graphManager.out(), correctOutput1, threshold)) // -1x
                result = false;
        }
        // 2x
        {
            LookupOscillator loscil(gain,2*inputTable.freq(),inputTable);
            GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            if(!areEqual(graphManager.out(), correctOutput2, threshold))
                result = false;
        }
        // -3x
        {
            LookupOscillator loscil(gain,-3*inputTable.freq(),inputTable);
            GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            if(!areEqual(graphManager.out(), correctOutput3, threshold))
                result = false;
        }
        log.Record(result, "LookupOscillator - changing playback speed (between buffers). no LPF.");
    }
}

#endif
