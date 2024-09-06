
#ifndef LookupOscillator2_Tests_hpp
#define LookupOscillator2_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator2.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestLookupOscillator2 (TestLog & log, const double threshold)
{
    {
        // original signal
        const lst::Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        lst::LookupTable inputTable {input, sampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (input, graphManager.out(), threshold), "LookupOscillator2 - original signal");
    }
    {
        // test gain
        const lst::Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 2.3;
        const double sampleRate = 1;

        lst::LookupTable inputTable {input, sampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), input * gain, threshold), "LookupOscillator2 - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const lst::Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        lst::LookupTable inputTable {input, originalSampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (newSampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - original speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const lst::Buffer input {0,3,6,9,12};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {0,4,8,12,1};

        const double gain = 1;
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        lst::LookupTable inputTable {input, originalSampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (newSampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - original speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const double relativeFrequency = 1.25;
        const lst::Buffer input {0,4,8,12,16};
        const lst::Buffer correctOutput {0,5,10,15,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        lst::LookupTable inputTable {input, sampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {relativeFrequency * inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - faster playback at orignal sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const double relativeFrequency = 0.6;
        const lst::Buffer input {0,5,10,15,20};
        const lst::Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        lst::LookupTable inputTable {input, sampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {relativeFrequency * inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const double relativeFrequency = -1;
        const lst::Buffer input {0,5,10,15,20};
        const lst::Buffer correctOutput {20,15,10,5,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        lst::LookupTable inputTable {input, sampleRate, lst::InterpolationStrategy::linear};
        lst::Constant frequency {relativeFrequency * inputTable.freq()};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - backwards playback at original speed and sample rate.");
    }
    {
        // variable speed playback
        const lst::Buffer motionInSamples {1,2,-1,-2,0};
        const lst::Buffer input {0,1,2,3,4};
        const lst::Buffer correctOutput {0,1,2,1,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        lst::LookupTable inputTable {input, sampleRate, lst::InterpolationStrategy::linear};
        lst::Buffer frequencies {motionInSamples * inputTable.freq()};
        lst::LookupTable frequencyTable {frequencies, lst::InterpolationStrategy::linear};
        lst::TabPlay frequency {frequencyTable, false};
        lst::LookupOscillator2 loscil {gain, frequency, inputTable};

        lst::GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - variable speed playback. no LPF.");
    }
}

#endif
