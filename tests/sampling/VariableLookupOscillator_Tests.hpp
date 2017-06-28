
#ifndef VariableLookupOscillator_Tests_hpp
#define VariableLookupOscillator_Tests_hpp

#include "SampleTable.h"
#include "VariableLookupOscillator.h"
#include "GraphManager.hpp"

void TestVariableLookupOscillator()
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        Constant gain(1);
        const double sampleRate = 1;
        Constant frequency(sampleRate/input.size());
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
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
        
        Constant gain(2.3);
        const double sampleRate = 1;
        Constant frequency(sampleRate/input.size());
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        for(size_t i=0; i<framesPerBuffer; ++i)
        {
            assert(areEqual(input[i]*gain.value(), output[i], THRESHOLD));
        }
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const std::vector<double> input
        {0,4,8,12,16};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,3,6,9,12};
        
        Constant gain(1);
        const double originalSampleRate = 3;
        const double newSampleRate = 4;
        
        const double T = 1./originalSampleRate;
        const double period = input.size()*T;
        Constant frequency(1./period);
        
        SampleTable inputTable(input,originalSampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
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
        
        Constant gain(1);
        const double originalSampleRate = 4;
        const double newSampleRate = 3;
        
        const double T = 1./originalSampleRate;
        const double period = input.size()*T;
        Constant frequency(1./period);
        
        SampleTable inputTable(input,originalSampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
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
        
        Constant gain(1);
        const double sampleRate = 48000;
        
        const double T = 1./sampleRate;
        const double period = input.size()*T;
        Constant frequency(1.25/period);
        
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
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
        
        Constant gain(1);
        const double sampleRate = 48000;
        
        const double T = 1./sampleRate;
        const double period = input.size()*T;
        Constant frequency(0.6/period);
        
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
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
        
        Constant gain(1);
        const double sampleRate = 48000;
        
        const double T = 1./sampleRate;
        const double period = input.size()*T;
        Constant frequency(-1./period);
        
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // variable playback speed
        const std::vector<double> input
        {0,1,2,3,4};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> motionInSamples
        {1,2,-1,-2,0};
        const std::vector<double> correctOutput
        {0,1,2,1,0};
        Constant gain(1);
        const double sampleRate = 48000;
        
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*sampleRate/framesPerBuffer);
        }
        
        SampleTable frequencyTable(frequencies, sampleRate);
        TabPlay frequency(&frequencyTable,false);
        
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // variable gain and speed
        const double sampleRate = 48000;

        const std::vector<double> input
        {0,1,2,3,4};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> motionInSamples
        {1,2,-1,-2,0};

        SampleTable gainTable(std::vector<double>{1,2,3,1,2}, sampleRate);
        TabPlay gain(&gainTable, false);
        
        const std::vector<double> correctOutput
        // before gain {0,1,2,1,0};
        {0,2,6,1,0};
        
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*sampleRate/framesPerBuffer);
        }
        
        SampleTable frequencyTable(frequencies, sampleRate);
        TabPlay frequency(&frequencyTable,false);
        
        SampleTable inputTable(input,sampleRate);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif
