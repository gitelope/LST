
#ifndef LookupOscillator2_Tests_hpp
#define LookupOscillator2_Tests_hpp

#include "LookupTable.hpp"
#include "LookupTable.hpp"
#include "LookupOscillator2.h"
#include "GraphManager.hpp"

void TestLookupOscillator2(TestLog & log)
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 1;
        const double sampleRate = 1;

        LookupTable inputTable(input,sampleRate);
        Constant frequency(inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(input, output, THRESHOLD), "LookupOscillator2 - original signal");
    }
    {
        // test gain
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 2.3;
        const double sampleRate = 1;

        LookupTable inputTable(input,sampleRate);
        Constant frequency(inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        bool result = true;
        for(size_t i=0; i<framesPerBuffer; ++i)
        {
            if(!areEqual(input[i]*gain, output[i], THRESHOLD))
                result = false;
        }
        log.Record(result, "LookupOscillator2 - test gain");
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
        Constant frequency(inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupOscillator2 - 1x playback speed at 4/3 orignal sample rate. linear interp. no LPF.");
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
        Constant frequency(inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupOscillator2 - 1x playback speed at 3/4 orignal sample rate. linear interp.");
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
        Constant frequency(1.25*inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupOscillator2 - 5/4x playback speed at orignal sample rate. linear interp. no LPF.");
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
        Constant frequency(0.6*inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupOscillator2 - 3/5x playback speed at orignal sample rate. linear interp.");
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
        Constant frequency(-1*inputTable.freq());
        LookupOscillator2 loscil(gain,&frequency,&inputTable);
        
        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupOscillator2 - backwards (-1x) playback speed at orignal sample rate.");
    }
    {
        // variable speed playback
        const std::vector<double> input
        {0,1,2,3,4};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> motionInSamples
        {1,2,-1,-2,0};
        const std::vector<double> correctOutput
        {0,1,2,1,0};
        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input,sampleRate);
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*inputTable.freq());
        }
        LookupTable frequencyTable(frequencies);
        TabPlay frequency(&frequencyTable,false);
        LookupOscillator2 loscil(gain,&frequency,&inputTable);

        GraphManager graphManager(&loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupOscillator2 - variable speed playback. no LPF.");
    }
}

#endif
