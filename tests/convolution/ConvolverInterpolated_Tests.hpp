
#ifndef ConvolverInterpolated_Tests_hpp
#define ConvolverInterpolated_Tests_hpp

#include "ConvolverInterpolated.hpp"

void TestConvolverInterpolated()
{
    {
        // test with ramping one-sample IR
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse1 = std::vector<double>{0};
        auto impulseResponse2 = std::vector<double>{4};
        
        auto input = std::vector<double>{1,1,1,1,1,1,1,1,1,1,1,1};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);

        long long tick = 0;
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{0,1,2,3};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // back to the first IR (0)
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{4,3,2,1};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // stay on first IR
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{0,0,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    {
        // test with ramping IR two samples wide
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse1 = std::vector<double>{0,0};
        auto impulseResponse2 = std::vector<double>{4,4};
        
        auto input = std::vector<double>{1,1,1,1,1,1,1,1};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);

        long long tick = 0;
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{0,1,3,5};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // back to the first IR (silence) for both IRs
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{3,0,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    {
        // IR 1: 2 samples, IR 2: 3 samples
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse1 = std::vector<double>{4,8};
        auto impulseResponse2 = std::vector<double>{8,16,32};
        
        auto input = std::vector<double>{1,2,3,4,0,0,0,0};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);

        long long tick = 0;
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{4,18,38,80};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // usage of shorter impulse should not result in
            // deletion of history from internal buffer "extra"
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.AddNewImpulseResponse(impulseResponse1);
            
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            auto correctOutput = std::vector<double>{104,96,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    {
        // IR 1: 3 samples, IR 2: 2 samples
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse1 = std::vector<double>{8,16,32};
        auto impulseResponse2 = std::vector<double>{4,8};
        
        auto input = std::vector<double>{1,1,1,1,1,1,1,1,0,0,0,0};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);

        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {8,23,52,41},
            {34,31,52,41},
            {26,8,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            convolver.Render( tick++ * framesPerBuffer );
            auto const & output = convolver.out();
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // IR double input length
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 3;
        
        auto impulseResponse1 = std::vector<double>{0,3,6,9,12,15};
        auto impulseResponse2 = std::vector<double>{0};
        
        auto input = std::vector<double>{1,2,4,0,0,0,0,0,0};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverInterpolated convolver(impulseResponse1, impulseResponse2, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        inputTable->PrepareToPlay(sampleRate, framesPerBuffer);

        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {0,3,10},
            {21,32,43},
            {36,20,0}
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
