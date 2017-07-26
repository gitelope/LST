
#ifndef LookupOscillator_Tests_hpp
#define LookupOscillator_Tests_hpp

#include "LookupTable.hpp"
#include "LookupOscillator.h"
#include "GraphManager.hpp"

void TestLookupOscillator(TestLog & log)
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        LookupTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,inputTable.freq(),&inputTable);

        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(input, output, THRESHOLD));
        log.Record(areEqual(output, input, THRESHOLD), "LookupOscillator - original signal");
    }
    {
        // test gain
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 2.3;
        const double sampleRate = 1;

        LookupTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        bool result = true;
        for(size_t i=0; i<framesPerBuffer; ++i)
        {
            if(!areEqual(input[i]*gain, output[i], THRESHOLD)) result = false;
        }
        log.Record(result, "LookupOscillator - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const std::vector<double> input
        {0,4,8,12,16};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,3,6,9,12};
        
        const double gain = 1;
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        LookupTable inputTable(input,originalSampleRate);
        LookupOscillator loscil(gain,inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "LookupOscillator - 1x playback speed at 4/3 orignal sample rate. linear interp. no LPF.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const std::vector<double> input
        {0,3,6,9,12};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,4,8,12,1};
        
        const double gain = 1;
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        LookupTable inputTable(input,originalSampleRate);
        LookupOscillator loscil(gain,inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "LookupOscillator - 1x playback speed at 3/4 orignal sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const std::vector<double> input
        {0,4,8,12,16};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,5,10,15,0};
        
        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,1.25*inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "LookupOscillator - 5/4x playback speed at orignal sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const std::vector<double> input
        {0,5,10,15,20};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,3,6,9,12};
        
        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,0.6*inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "LookupOscillator - 3/5x playback speed at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const std::vector<double> input
        {0,5,10,15,20};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {20,15,10,5,0};
        
        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,-1*inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "LookupOscillator - backwards (-1x) playback speed at orignal sample rate.");
    }
    {
        // backwards (-1x) playback at orignal sample rate
        // followed by buffer at 2x playback speed
        // and buffer at -3x
        const std::vector<double> input
        {0,5,10,15,20};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput1
        {20,15,10,5,0}; // -1x
        const std::vector<double> correctOutput2
        {0,10,20,5,15}; //  2x
        const std::vector<double> correctOutput3
        {20,5,15,0,10}; // -3x
        
        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,-1*inputTable.freq(),&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        bool result = true;
        {
            const auto output = graphManager.out();
            if(!areEqual(output, correctOutput1, THRESHOLD)) // -1x
                result = false;
        }
        loscil.SetFrequency(2*inputTable.freq()); // 2x
        {
            const auto output = graphManager.out();
            if(!areEqual(output, correctOutput2, THRESHOLD))
                result = false;
        }
        loscil.SetFrequency(-3*inputTable.freq()); // -3x
        {
            const auto output = graphManager.out();
            if(!areEqual(output, correctOutput3, THRESHOLD))
                result = false;
        }
        log.Record(result, "LookupOscillator - backwards (-1x) playback at orignal sample rate followed by buffer at 2x playback speed and then buffer at -3x. no LPF.");
    }
}

#endif
