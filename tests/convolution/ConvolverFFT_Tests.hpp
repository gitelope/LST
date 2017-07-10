
#ifndef ConvolverFFT_Tests_hpp
#define ConvolverFFT_Tests_hpp

#include "ConvolverFFT.hpp"
#include "WritableTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestConvolverFFT()
{
    {
        // test with impulse
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1};
        
        auto input = std::vector<double>{2,7,9,6};
        // would rather not pass sr to SampleTable ctor
        WritableTable table(input);
        TabPlay inputTable(&table,false);
        
        ConvolverFFT convolver(impulseResponse, &inputTable);
        
        GraphManager graphManager(&convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            const auto output = graphManager.out();
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            const auto output = graphManager.out();
            const auto correctOutput = std::vector<double>{0,0,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        // would rather not pass sr to SampleTable ctor
        WritableTable table(input);
        TabPlay inputTable(&table,false);
        
        ConvolverFFT convolver(impulseResponse, &inputTable);
        
        GraphManager graphManager(&convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,9},
            {7,4,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            const auto output = graphManager.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        // would rather not pass sr to SampleTable ctor
        WritableTable table(input);
        TabPlay inputTable(&table,false);
        
        ConvolverFFT convolver(impulseResponse, &inputTable);
        
        GraphManager graphManager(&convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {10,9,7,4},
            {0,0,0,0}
            
        };
        for( auto const & correctOutput : correctOutputs )
        {
            const auto output = graphManager.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1,1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        // would rather not pass sr to SampleTable ctor
        WritableTable table(input);
        TabPlay inputTable(&table,false);
        
        ConvolverFFT convolver(impulseResponse, &inputTable);
        
        GraphManager graphManager(&convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {10,10,9,7},
            {4,0,0,0}
            
        };
        for( auto const & correctOutput : correctOutputs )
        {
            const auto output = graphManager.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
}

#endif
