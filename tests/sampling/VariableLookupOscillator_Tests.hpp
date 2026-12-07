// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableLookupOscillator_Tests_hpp
#define VariableLookupOscillator_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/VariableLookupOscillator.hpp>

void TestVariableLookupOscillator (TestLog & log, const double threshold)
{
    {
        // original signal
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        Constant gain(1);
        const double sampleRate = 1;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Constant frequency(inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(input, graphManager.out(), threshold),"VariableLookupOscillator - original signal");
    }
    {
        // test gain
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        Constant gain(2.3);
        const double sampleRate = 1;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Constant frequency(inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record (areEqual (gain.value() * input, graphManager.out(), threshold),"VariableLookupOscillator - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        Constant gain(1);
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        LookupTable inputTable(input,originalSampleRate,InterpolationStrategy::linear);
        Constant frequency(inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - original playback speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const Buffer input {0,3,6,9,12};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,4,8,12,1};

        Constant gain(1);
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        LookupTable inputTable(input,originalSampleRate,InterpolationStrategy::linear);
        Constant frequency(inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - original playback speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,5,10,15,0};

        Constant gain(1);
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Constant frequency(1.25*inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - faster playback at original sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        Constant gain(1);
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Constant frequency(0.6*inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {20,15,10,5,0};

        Constant gain(1);
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Constant frequency(-1*inputTable.freq());
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - backwards playback at original speed and sample rate.");
    }
    {
        // variable playback speed
        const Buffer input {0,1,2,3,4};

        const int framesPerBuffer = input.size();
        const Buffer motionInSamples {1,2,-1,-2,0};
        const Buffer correctOutput {0,1,2,1,0};
        Constant gain(1);
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Buffer frequencies {inputTable.freq() * motionInSamples};
        LookupTable frequencyTable(frequencies, InterpolationStrategy::linear);
        TabPlay frequency(frequencyTable,false);
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - variable playback speed at orignal sample rate. no LPF.");
    }
    {
        // variable gain and speed
        const double sampleRate = 48000;

        const Buffer input {0,1,2,3,4};
        const Buffer gains {1,2,3,1,2};

        const int framesPerBuffer = input.size();
        const Buffer motionInSamples {1,2,-1,-2,0};

        const Buffer correctOutput {0,2,6,1,0}; // before gain {0,1,2,1,0};

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        Buffer frequencies {inputTable.freq() * motionInSamples};
        LookupTable gainTable(gains, InterpolationStrategy::linear);
        TabPlay gain(gainTable, false);
        LookupTable frequencyTable(frequencies, InterpolationStrategy::linear);
        TabPlay frequency(frequencyTable,false);
        VariableLookupOscillator loscil(gain,frequency,inputTable);

        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableLookupOscillator - variable gain and speed at orignal sample rate. no LPF.");
    }
}

#endif
