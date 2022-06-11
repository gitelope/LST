
#ifndef LookupOscillator2_Tests_hpp
#define LookupOscillator2_Tests_hpp

#include "lst/LookupTable.hpp"
#include "lst/LookupTable.hpp"
#include "lst/LookupOscillator2.hpp"
#include "lst/GraphManager.hpp"
#include "helper_functions.hpp"

void TestLookupOscillator2 (TestLog & log, const double threshold)
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 1;
        const double sampleRate = 1;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(input, output, threshold), "LookupOscillator2 - original signal");
    }
    {
        // test gain
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 2.3;
        const double sampleRate = 1;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();

        std::vector<double> scaledInput;
        for(auto const & eachSample : input)
            scaledInput.emplace_back(gain*eachSample);

        log.Record(areEqual(output,scaledInput,threshold), "LookupOscillator2 - test gain");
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

        lst::LookupTable inputTable(input,originalSampleRate,lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"LookupOscillator2 - original speed at higher sample rate. linear interp.");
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

        lst::LookupTable inputTable(input,originalSampleRate,lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"LookupOscillator2 - original speed at lower sample rate. linear interp.");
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

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(1.25*inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"LookupOscillator2 - faster playback at orignal sample rate. linear interp. no LPF.");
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

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(0.6*inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"LookupOscillator2 - slower playback at orignal sample rate. linear interp.");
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

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(-1*inputTable.freq());
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"LookupOscillator2 - backwards playback at original speed and sample rate.");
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

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*inputTable.freq());
        }
        lst::LookupTable frequencyTable(frequencies, lst::InterpolationStrategy::linear);
        lst::TabPlay frequency(frequencyTable,false);
        lst::LookupOscillator2 loscil(gain,frequency,inputTable);

        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"LookupOscillator2 - variable speed playback. no LPF.");
    }
}

#endif
