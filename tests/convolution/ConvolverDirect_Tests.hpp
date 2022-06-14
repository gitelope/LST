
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
        
        auto impulseResponse = std::vector<double>{1};
        
        auto input = std::vector<double>{1,2,3,4};
        lst::LookupTable table(input,lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverDirect convolver(impulseResponse, inputTable);

        const std::vector<double> correctOutput
        {1,2,3,4,  0,0,0,0};

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out(); // input table
        const auto output2 = graphManager.out(); // silence after table
        output.insert(std::end(output), std::begin(output2), std::end(output2));

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n - 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        lst::LookupTable table(input,lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::ConvolverDirect convolver(impulseResponse, inputTable);

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        std::vector<double> correctOutput
        {1,3,6,10,  9,7,4,0};

        auto output = graphManager.out();
        const auto output2 = graphManager.out();
        output.insert(std::end(output), std::begin(output2), std::end(output2));

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m > n - 1");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m == n - 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        
        lst::ConvolverDirect convolver(impulseResponse, inputTable);

        lst::GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        //long long tick = 0;
        const std::vector<double> correctOutput
        {1,3,6,10, 10,9,7,4,  0,0,0,0};

        unsigned int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            const auto newOutput = graphManager.out();
            output.insert(std::end(output), std::begin(newOutput), std::end(newOutput));
        }

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m = n - 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n - 1
        
        const double sampleRate = 1; //samples per second
        auto input = std::vector<double>{1,2,3,4};
        const std::size_t framesPerBuffer = input.size();
        
        auto impulseResponse = std::vector<double>{1,1,1,1,1,1};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        
        lst::ConvolverDirect convolver(impulseResponse, inputTable);
        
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
        
        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m < n - 1");
    }
}

#endif
