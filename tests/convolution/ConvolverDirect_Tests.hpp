
#ifndef ConvolverDirect_Tests_hpp
#define ConvolverDirect_Tests_hpp

#include "ConvolverDirect.hpp"
#include "GraphManager.hpp"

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
        
        SharedSource convolver = std::make_shared<ConvolverDirect>(impulseResponse, inputTable);

        GraphManager gm;
        gm.Schedule(convolver);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            gm.Render(0);
            const auto output = gm.out();
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            gm.Render(0);
            const auto output = gm.out();
            const auto correctOutput = std::vector<double>{0,0,0,0};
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
        
        SharedSource convolver =std::make_shared<ConvolverDirect>(impulseResponse, inputTable);

        GraphManager gm;
        gm.Schedule(convolver);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {9,7,4,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            gm.Render(0);
            const auto output = gm.out();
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
        
        SharedSource convolver = std::make_shared<ConvolverDirect>(impulseResponse, inputTable);

        GraphManager gm;
        gm.Schedule(convolver);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);
        //long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {10,9,7,4},
            {0,0,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            gm.Render(0);
            const auto output = gm.out();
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
        
        SharedSource convolver = std::make_shared<ConvolverDirect>(impulseResponse, inputTable);
        
        GraphManager gm;
        gm.Schedule(convolver);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,10},
            {10,10,9,7},
            {4,0,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            gm.Render(0);
            const auto output = gm.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
}

#endif
