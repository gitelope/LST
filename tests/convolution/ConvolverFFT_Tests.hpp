
#ifndef ConvolverFFT_Tests_hpp
#define ConvolverFFT_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/convolution/ConvolverFFT.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestConvolverFFT (TestLog & log, const double threshold)
{
    {
        // test with impulse

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulse {1};

        const Buffer input {2,7,9,6};

        const Buffer correctOutput {2,7,9,6, 0,0,0,0}; // pull two buffers

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverFFT convolver(impulse, inputTable);
        GraphManager graphManager(convolver);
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

        const Buffer impulseResponse {1,1,1};

        const Buffer input {1,2,3,4};
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);

        ConvolverFFT convolver(impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,9,  7,4,0,0};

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

        const Buffer impulseResponse {1,1,1,1,1};

        const Buffer input {1,2,3,4};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverFFT convolver(impulseResponse, inputTable);
        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  10,9,7,4,  0,0,0,0};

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

        const Buffer impulseResponse {1,1,1,1,1,1};

        const Buffer input {1,2,3,4};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverFFT convolver(impulseResponse, inputTable);
        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  10,10,9,7,  4,0,0,0};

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
