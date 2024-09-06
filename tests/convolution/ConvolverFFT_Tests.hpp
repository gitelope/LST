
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
        const int framesPerBuffer = 4;

        const lst::Buffer impulse {1};

        const lst::Buffer input {2,7,9,6};

        const lst::Buffer correctOutput {2,7,9,6, 0,0,0,0}; // pull two buffers

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverFFT convolver(impulse, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & newOutput = graphManager.out();
        output.append (newOutput);

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n-1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const lst::Buffer impulseResponse {1,1,1};

        const lst::Buffer input {1,2,3,4};
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);

        lst::ConvolverFFT convolver(impulseResponse, inputTable);

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const lst::Buffer correctOutput {1,3,6,9,  7,4,0,0};

        auto output = graphManager.out();
        auto const & newOutput = graphManager.out();
        output.append (newOutput);

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m > n-1. impulseResponse.size < input.size + 1.");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m = n-1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const lst::Buffer impulseResponse {1,1,1,1,1};

        const lst::Buffer input {1,2,3,4};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverFFT convolver(impulseResponse, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const lst::Buffer correctOutput {1,3,6,10,  10,9,7,4,  0,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m = n-1. impulseResponse.size = input.size + 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n-1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const lst::Buffer impulseResponse {1,1,1,1,1,1};

        const lst::Buffer input {1,2,3,4};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverFFT convolver(impulseResponse, inputTable);
        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const lst::Buffer correctOutput {1,3,6,10,  10,10,9,7,  4,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m < n-1. impulseResponse.size > input.size + 1");
    }
}

#endif
