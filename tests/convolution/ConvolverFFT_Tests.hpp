
#ifndef ConvolverFFT_Tests_hpp
#define ConvolverFFT_Tests_hpp

#include <convolution/ConvolverFFT.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestConvolverFFT (TestLog & log, const double threshold)
{
    {
        // test with impulse
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulse{1};
        
        const std::vector<double> input {2,7,9,6};
        const std::vector<double> correctOutput {2,7,9,6, 0,0,0,0}; // pull two buffers

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverFFT convolver(impulse, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        const auto newOutput = graphManager.out();
        output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n-1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        
        lst::ConvolverFFT convolver(impulseResponse, inputTable);
        
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const std::vector<double> correctOutput
        {1,3,6,9,  7,4,0,0};

        auto output = graphManager.out();
        const auto newOutput = graphManager.out();
        output.insert(std::end(output),std::begin(newOutput),std::end(newOutput));
        
        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m > n-1. impulseResponse.size < input.size + 1.");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m = n-1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulseResponse {1,1,1,1,1};
        
        const std::vector<double> input {1,2,3,4};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverFFT convolver(impulseResponse, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const std::vector<double> correctOutput
        {1,3,6,10,  10,9,7,4,  0,0,0,0};

        unsigned int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            const auto newOutput = graphManager.out();
            output.insert(std::end(output), std::begin(newOutput), std::end(newOutput));
        }

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m = n-1. impulseResponse.size = input.size + 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n-1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        const std::vector<double> impulseResponse {1,1,1,1,1,1};
        
        const std::vector<double> input {1,2,3,4};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverFFT convolver(impulseResponse, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const std::vector<double> correctOutput
        {1,3,6,10,  10,10,9,7,  4,0,0,0};

        unsigned int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            const auto newOutput = graphManager.out();
            output.insert(std::end(output), std::begin(newOutput), std::end(newOutput));
        }
        
        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m < n-1. impulseResponse.size > input.size + 1");
    }
}

#endif
