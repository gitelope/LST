
#ifndef ConvolverDirect_Tests_hpp
#define ConvolverDirect_Tests_hpp

#include "ConvolverDirect.hpp"

void TestConvolverDirect()
{
    {
        // test with impulse
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1};
        
        auto input = std::vector<double>{1,2,3,4};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);
        long long tick = 0;
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto output = convolver.out();
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto output = convolver.out();
            auto correctOutput = std::vector<double>{0,0,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1,1,1,1};
        
        auto input = std::vector<double>{1,2,3,4};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {9,7,4,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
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
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {10,9,7,4},
            {0,0,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        
        const double sampleRate = 1; //samples per second
        auto input = std::vector<double>{1,2,3,4};
        const std::size_t framesPerBuffer = input.size();
        
        auto impulseResponse = std::vector<double>{1,1,1,1,1,1};
        
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {10,10,9,7},
            {4,0,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
}

#endif
