
#ifndef LookupOscillator_Tests_hpp
#define LookupOscillator_Tests_hpp

#include "SampleTable.h"
#include "LookupOscillator.h"
#include "GraphManager.hpp"

void TestLookupOscillator()
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;
        const double frequency = sampleRate/input.size();
        SampleTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);

        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(input, output, THRESHOLD));
    }
    {
        // test gain
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 2.3;
        const double sampleRate = 1;
        const double frequency = sampleRate/input.size();
        SampleTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        for(size_t i=0; i<framesPerBuffer; ++i)
        {
            assert(areEqual(input[i]*gain, output[i], THRESHOLD));
        }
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

        const double T = 1./originalSampleRate;
        const double period = input.size()*T;
        const double frequency = 1./period;

        SampleTable inputTable(input,originalSampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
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
        
        const double T = 1./originalSampleRate;
        const double period = input.size()*T;
        const double frequency = 1./period;
        
        SampleTable inputTable(input,originalSampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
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

        const double T = 1./sampleRate;
        const double period = input.size()*T;
        const double frequency = 1.25/period;
        
        SampleTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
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
        
        const double T = 1./sampleRate;
        const double period = input.size()*T;
        const double frequency = 0.6/period;
        
        SampleTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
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
        
        const double T = 1./sampleRate;
        const double period = input.size()*T;
        const double frequency = -1./period;
        
        SampleTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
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
        
        const double T = 1./sampleRate;
        const double period = input.size()*T;
        const double frequency = -1./period;
        
        SampleTable inputTable(input,sampleRate);
        LookupOscillator loscil(gain,frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput1, THRESHOLD)); // -1x
        }
        loscil.SetFrequency(2./period); // 2x
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput2, THRESHOLD));
        }
        loscil.SetFrequency(-3./period); // -3x
        {
            const auto output = graphManager.out();
            assert(areEqual(output, correctOutput3, THRESHOLD*10));
        }
    }
}

#endif
