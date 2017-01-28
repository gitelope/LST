
#ifndef ConvolutionTests_h
#define ConvolutionTests_h

#include <iostream>
#include <memory>
// from LST:
#include "Source.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "ConvolverDirect.hpp"
#include "ConvolverFFT.hpp"
#include "ConvolverInterpolated.hpp"
#include "Kernel.h"

void TestConvolution();
void TestKernel();
void TestConvolverDirect();
void TestConvolverFFT();
void TestConvolverInterpolated(); // interpolates per sample between 2 IRs in the time domain

void TestConvolution()
{
    TestKernel();
    TestConvolverDirect();
    TestConvolverFFT();
    TestConvolverInterpolated();
    std::cout << "passed - convolution" << std::endl;
}

void TestConvolverDirect()
{
    {
        // test with impulse
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{0,0,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1.,3.,6.,10.},
            {9.,7.,4.,0.}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            auto const & output = convolver.out( tick++ * framesPerBuffer );
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1.,3.,6.,10.},
            {10.,9.,7.,4.},
            {0.,0.,0.,0.}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            auto const & output = convolver.out( tick++ * framesPerBuffer );
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        
        const double sampleRate = 1; //samples per second
        auto input = std::vector<double>{1.,2.,3.,4.};
        const std::size_t framesPerBuffer = input.size();
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.,1.,1.};
        
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1.,3.,6.,10.},
            {10.,10.,9.,7.},
            {4.,0.,0.,0.}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            auto const & output = convolver.out( tick++ * framesPerBuffer );
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
}
void TestConvolverFFT()
{
    {
        // test with impulse
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.};
        
        auto input = std::vector<double>{2.,7.,9.,6.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverFFT convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{0,0,0,0};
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
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverFFT convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {1,3,6,9},
            {7,4,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            auto const & output = convolver.out( tick++ * framesPerBuffer );
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverFFT convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{10.,9.,7.,4.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{0.,0.,0.,0.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
    
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.,1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverFFT convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{10.,10.,9.,7.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{4.,0.,0.,0.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }
}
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
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{0,1,2,3};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // back to the first IR (0)
            convolver.AddNewImpulseResponse(impulseResponse1);
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{4,3,2,1};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // stay on first IR
            convolver.AddNewImpulseResponse(impulseResponse1);
            auto output = convolver.out( tick++ * framesPerBuffer );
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
        
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{0,1,3,5};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // back to the first IR (silence) for both IRs
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.AddNewImpulseResponse(impulseResponse1);
            auto output = convolver.out( tick++ * framesPerBuffer );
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
        
        long long tick = 0;
        {
            auto output = convolver.out( tick++ * framesPerBuffer );
            auto correctOutput = std::vector<double>{4,18,38,80};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // usage of shorter impulse should not result in
            // deletion of history from internal buffer "extra"
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.AddNewImpulseResponse(impulseResponse1);
            
            auto output = convolver.out( tick++ * framesPerBuffer );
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
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {8,23,52,41},
            {34,31,52,41},
            {26,8,0,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            auto const & output = convolver.out( tick++ * framesPerBuffer );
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
        
        long long tick = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {0,3,10},
            {21,32,43},
            {36,20,0}
        };
        for( auto const & correctOutput : correctOutputs )
        {
            auto const & output = convolver.out( tick++ * framesPerBuffer );
            assert( areEqual( output, correctOutput, THRESHOLD ) );
        }
    }
}
void TestKernel()
{
    {
        // testing Kernel/Kernel convolution
        
        Kernel a{{1,1,1}, 1};
        Kernel b{{1,1,1}, 1};
        
        // For long string of convolutions,
        // better to appropriately allocate
        // a ahead of time.
        a.ConvolveWith(b);
        Kernel correctResult{{1,2,3,2,1}, 2};
        assert(a == correctResult);
    }
    {
        // no added shift, empty destination
        
        Kernel a{{1,2,3}, 1};
        const double shift = 0;
        auto destination = std::vector<double>{}; // testing with destination size 0
        auto correctOutput = std::vector<double>{2,3}; // truncation of f(t) at t<0
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(areEqual(destination, correctOutput, THRESHOLD));
    }
    {
        // integer delay, non-empty and padded (pre-allocated) destination
        
        Kernel a{{1,2,3}, 1};
        const double shift = 3;
        auto destination = std::vector<double>{1,2,3,4,5,0,0,0,0,0}; // 10 elements
        auto correctOutput = std::vector<double>{1,2,4,6,8,0,0,0,0,0};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(areEqual(destination, correctOutput, THRESHOLD));
    }
    {
        // fractional delay
        
        Kernel a{{1,2,3,4,5}, 2};
        const double shift = 1.5;
        auto destination = std::vector<double>{};
        //left edge gets truncated
        auto correctOutput = std::vector<double>{1.5,2.5,3.5,4.5,2.5};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(areEqual(destination, correctOutput, THRESHOLD));
    }
    {
        // fractional delay, non-empty destination
        
        Kernel a{{1,2,3,4,5}, 2};
        const double shift = 1.5;
        auto destination = std::vector<double>{1,2,3,4};
        //left edge gets truncated
        // 1.5,2.5,3.5,4.5,2.5 + 1,2,3,4
        auto correctOutput = std::vector<double>{2.5,4.5,6.5,8.5,2.5};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(areEqual(destination, correctOutput, THRESHOLD));
    }
    {
        // fractional delay (frac != 0.5)
        
        Kernel a{{-2,3,-1}, 1};
        const double shift = 3.1; // 0.1 fractional part
        auto destination = std::vector<double>{};
        //left edge gets truncated
        auto correctOutput = std::vector<double>{0,0,-1.8,2.5,-0.6,-0.1};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        assert(areEqual(destination, correctOutput, THRESHOLD));
    }
}

#endif
