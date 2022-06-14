
#ifndef LookupOscillator_Tests_hpp
#define LookupOscillator_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestLookupOscillator (TestLog & log, const double threshold)
{
    {
        // original signal
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "LookupOscillator - original signal");
    }
    {
        // test gain
        const std::vector<double> input
        {0,1,2,3};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 2.3;
        const double sampleRate = 1;

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);
        lst::LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();

        std::vector<double> scaledInput;
        for(auto const & eachSample : input)
            scaledInput.emplace_back(gain*eachSample);
        
        log.Record(areEqual(output,scaledInput,threshold), "LookupOscillator - test gain");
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

        lst::LookupTable inputTable(input, originalSampleRate, lst::InterpolationStrategy::linear);
        lst::LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "LookupOscillator - original playback speed at higher sample rate. linear interp.");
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

        lst::LookupTable inputTable(input, originalSampleRate, lst::InterpolationStrategy::linear);
        lst::LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "LookupOscillator - original playback speed at lower sample rate. linear interp.");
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
        lst::LookupOscillator loscil(gain,1.25*inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "LookupOscillator - faster playback at orignal sample rate. linear interp. no LPF.");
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
        lst::LookupOscillator loscil(gain,0.6*inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "LookupOscillator - slower playback at orignal sample rate. linear interp.");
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
        lst::LookupOscillator loscil(gain,-1*inputTable.freq(),inputTable);
        lst::GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "LookupOscillator - backwards playback at orignal sample rate.");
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

        lst::LookupTable inputTable(input, sampleRate, lst::InterpolationStrategy::linear);

        bool result = true;
        // -1x (backwards, original speed)
        {
            lst::LookupOscillator loscil(gain,-1*inputTable.freq(),inputTable);
            lst::GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            const auto output = graphManager.out();
            if(!areEqual(output, correctOutput1, threshold)) // -1x
                result = false;
        }
        // 2x
        {
            lst::LookupOscillator loscil(gain,2*inputTable.freq(),inputTable);
            lst::GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            const auto output = graphManager.out();
            if(!areEqual(output, correctOutput2, threshold))
                result = false;
        }
        // -3x
        {
            lst::LookupOscillator loscil(gain,-3*inputTable.freq(),inputTable);
            lst::GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            const auto output = graphManager.out();
            if(!areEqual(output, correctOutput3, threshold))
                result = false;
        }
        log.Record(result, "LookupOscillator - changing playback speed (between buffers). no LPF.");
    }
}

#endif
