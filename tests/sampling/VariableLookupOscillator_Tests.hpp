
#ifndef VariableLookupOscillator_Tests_hpp
#define VariableLookupOscillator_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/VariableLookupOscillator.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestVariableLookupOscillator (TestLog & log, const double threshold)
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        lst::Constant gain(1);
        const double sampleRate = 1;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(input, output, threshold),"VariableLookupOscillator - original signal");
    }
    {
        // test gain
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        lst::Constant gain(2.3);
        const double sampleRate = 1;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();

        bool result = true;
        for(size_t i=0; i<framesPerBuffer; ++i)
        {
            if(!areEqual(input[i]*gain.value(), output[i], threshold))
                result = false;
        }
        log.Record(result,"VariableLookupOscillator - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const std::vector<double> input
        {0,4,8,12,16};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,3,6,9,12};
        
        lst::Constant gain(1);
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        lst::LookupTable inputTable(input,originalSampleRate,lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - original playback speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const std::vector<double> input
        {0,3,6,9,12};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,4,8,12,1};
        
        lst::Constant gain(1);
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        lst::LookupTable inputTable(input,originalSampleRate,lst::InterpolationStrategy::linear);
        lst::Constant frequency(inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - original playback speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const std::vector<double> input
        {0,4,8,12,16};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,5,10,15,0};
        
        lst::Constant gain(1);
        const double sampleRate = 48000;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(1.25*inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - faster playback at original sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const std::vector<double> input
        {0,5,10,15,20};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,3,6,9,12};
        
        lst::Constant gain(1);
        const double sampleRate = 48000;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(0.6*inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const std::vector<double> input
        {0,5,10,15,20};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {20,15,10,5,0};
        
        lst::Constant gain(1);
        const double sampleRate = 48000;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::Constant frequency(-1*inputTable.freq());
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - backwards playback at original speed and sample rate.");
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
        lst::Constant gain(1);
        const double sampleRate = 48000;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*inputTable.freq());
        }
        lst::LookupTable frequencyTable(frequencies, lst::InterpolationStrategy::linear);
        lst::TabPlay frequency(frequencyTable,false);
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - variable playback speed at orignal sample rate. no LPF.");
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
        
        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        std::vector <double> frequencies;
        for(auto const & m : motionInSamples)
        {
            frequencies.push_back(m*inputTable.freq());
        }
        lst::LookupTable gainTable(gains, lst::InterpolationStrategy::linear);
        lst::TabPlay gain(gainTable, false);
        lst::LookupTable frequencyTable(frequencies, lst::InterpolationStrategy::linear);
        lst::TabPlay frequency(frequencyTable,false);
        lst::VariableLookupOscillator loscil(gain,frequency,inputTable);
        
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableLookupOscillator - variable gain and speed at orignal sample rate. no LPF.");
    }
}

#endif
