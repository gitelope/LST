
#ifndef VariableLookupOscillator_Tests_hpp
#define VariableLookupOscillator_Tests_hpp

#include "LookupTableNew.hpp"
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

        LookupTableNew inputTable(input,sampleRate);
        Constant frequency(inputTable.freq());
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

        LookupTableNew inputTable(input,sampleRate);
        Constant frequency(inputTable.freq());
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

        LookupTableNew inputTable(input,originalSampleRate);
        Constant frequency(inputTable.freq());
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

        LookupTableNew inputTable(input,originalSampleRate);
        Constant frequency(inputTable.freq());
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

        LookupTableNew inputTable(input,sampleRate);
        Constant frequency(1.25*inputTable.freq());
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

        LookupTableNew inputTable(input,sampleRate);
        Constant frequency(0.6*inputTable.freq());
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

        LookupTableNew inputTable(input,sampleRate);
        Constant frequency(-1*inputTable.freq());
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

        LookupTableNew inputTable(input,sampleRate);
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*inputTable.freq());
        }
        LookupTableNew frequencyTable(frequencies);
        TabPlay frequency(&frequencyTable,false);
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
        std::vector<double> gains
        {1,2,3,1,2};

        const size_t framesPerBuffer = input.size();
        const std::vector<double> motionInSamples
        {1,2,-1,-2,0};

        const std::vector<double> correctOutput
        // before gain {0,1,2,1,0};
        {0,2,6,1,0};
        
        LookupTableNew inputTable(input,sampleRate);
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*inputTable.freq());
        }
        LookupTableNew gainTable(gains);
        TabPlay gain(&gainTable, false);
        LookupTableNew frequencyTable(frequencies);
        TabPlay frequency(&frequencyTable,false);
        VariableLookupOscillator loscil(&gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif
