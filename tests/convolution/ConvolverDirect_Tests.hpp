
#ifndef ConvolverDirect_Tests_hpp
#define ConvolverDirect_Tests_hpp

#include <convolution/ConvolverDirect.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestConvolverDirect (TestLog & log, const double threshold)
{
    {
        // test with impulse (the identity for convolution)

        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;

        lst::Buffer impulseResponse {1};

        lst::Buffer input {1,2,3,4};
        lst::LookupTable table (input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverDirect convolver (impulseResponse, inputTable);

        const lst::Buffer correctOutput {1,2,3,4,  0,0,0,0};

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out(); // input table
        auto const & output2 = graphManager.out(); // silence after table
        output.append (output2);

        log.Record (areEqual (output, correctOutput, threshold),"ConvolverDirect - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n - 1

        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;

        const lst::Buffer impulseResponse {1,1,1,1};

        const lst::Buffer input {1,2,3,4};
        lst::LookupTable table(input,lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverDirect convolver(impulseResponse, inputTable);

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const lst::Buffer correctOutput {1,3,6,10,  9,7,4,0};

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m > n - 1");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m == n - 1

        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;

        const lst::Buffer impulseResponse {1,1,1,1,1};

        const lst::Buffer input {1,2,3,4};
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);

        lst::ConvolverDirect convolver(impulseResponse, inputTable);

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const lst::Buffer correctOutput {1,3,6,10, 10,9,7,4,  0,0,0,0};

        unsigned int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m = n - 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n - 1

        const double sampleRate = 1; //samples per second
        const lst::Buffer input {1,2,3,4};
        const int framesPerBuffer = input.size();

        const lst::Buffer impulseResponse {1,1,1,1,1,1};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);

        lst::ConvolverDirect convolver (impulseResponse, inputTable);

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

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m < n - 1");
    }
}

#endif
