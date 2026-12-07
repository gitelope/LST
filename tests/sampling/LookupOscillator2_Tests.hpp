// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LookupOscillator2_Tests_hpp
#define LookupOscillator2_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator2.hpp>

void TestLookupOscillator2 (TestLog & log, const double threshold)
{
    {
        // original signal
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (input, graphManager.out(), threshold), "LookupOscillator2 - original signal");
    }
    {
        // test gain
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 2.3;
        const double sampleRate = 1;

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), input * gain, threshold), "LookupOscillator2 - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        LookupTable inputTable {input, originalSampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (newSampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - original speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const Buffer input {0,3,6,9,12};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,4,8,12,1};

        const double gain = 1;
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        LookupTable inputTable {input, originalSampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (newSampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - original speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const double relativeFrequency = 1.25;
        const Buffer input {0,4,8,12,16};
        const Buffer correctOutput {0,5,10,15,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {relativeFrequency * inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - faster playback at orignal sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const double relativeFrequency = 0.6;
        const Buffer input {0,5,10,15,20};
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {relativeFrequency * inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const double relativeFrequency = -1;
        const Buffer input {0,5,10,15,20};
        const Buffer correctOutput {20,15,10,5,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {relativeFrequency * inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - backwards playback at original speed and sample rate.");
    }
    {
        // variable speed playback
        const Buffer motionInSamples {1,2,-1,-2,0};
        const Buffer input {0,1,2,3,4};
        const Buffer correctOutput {0,1,2,1,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Buffer frequencies {motionInSamples * inputTable.freq()};
        LookupTable frequencyTable {frequencies, InterpolationStrategy::linear};
        TabPlay frequency {frequencyTable, false};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - variable speed playback. no LPF.");
    }
}

#endif
