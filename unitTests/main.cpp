

#include <iostream>
using std::cout; using std::endl;

#include <cassert>
#include <vector>
#include <memory>

// convolution
#include "Kernel.h"
#include "ConvolverDirect.hpp"
#include "ConvolverFFT.hpp"
#include "ConvolverInterpolated.hpp"

#include "Source.h"
#include "Constant.h"
#include "Add.h"
#include "Subtract.h"
#include "Multiply.h"
#include "Gain.h"
#include "WritableTable.h"
#include "SampleTable.h"
#include "ArrayWrapper.h"
#include "TabPlay.h"
#include "LowpassFilter.h"
#include "HighpassFilter.h"
#include "Mixer.h"
#include "VariableMixer.h"
#include "Delay.h"

bool areEqual(std::vector<double> const & a, std::vector<double> const & b, double threshold);
bool areEqual(double a, double b, double threshold);

void TestConvolution();
void TestKernel();
void TestConvolverDirect();
void TestConvolverFFT();
// interpolates per sample between 2 IRs in the time domain
void TestConvolverInterpolated();

void TestDelayEffects();
void TestDelay();

void TestSimpleMathematicalOperations();
void TestAdd();
void TestConstant();
void TestMixer();
void TestVariableMixer();
void TestMultiply();
void TestGain();
void TestSubtract();

void TestSampling();
void TestWritableTable();
void TestTabPlay();
void TestSampleTable();

void TestArrayWrapper();

void TestFilters();
void TestLowpassFilter();
void TestHighpassFilter();

// Can I do this without T?
// Can I use std::vector & v
// instead of std::vector<T> & v?

// can't i just use a for each?
template <typename T>
void PrintVector(std::vector<T> & v)
{
    for(size_t i = 0; i < v.size(); ++i)
    {
        std::cout << v[i] << std::endl;
    }
}

// if comparing essentially integers,
// this one-size-fits-all threshold should be fine
const double THRESHOLD = 1e-10;

int main(int argc, const char * argv[])
{
    
    TestConvolution();
    TestDelayEffects();
    TestFilters();
    TestSimpleMathematicalOperations();
    TestSampling();
    TestArrayWrapper();
    std::cout << "\nAll tests passed.\n" << endl;
    return 0;
}

// test floating-point vectors for equality by comparing difference
// to a threshold.
bool areEqual(std::vector<double> const & a,
              std::vector<double> const & b,
              double threshold)
{
    assert(a.size() == b.size());
    
    bool equality = true;
    for (std::size_t i =0; i < a.size(); ++i) {
        if( std::abs(a[i] - b[i]) > threshold )
            equality = false;
    }
    return equality;
}
bool areEqual(double a,
              double b,
              double threshold)
{

    if( std::abs(a - b) > threshold ) return false;
    else return true;
}
void TestConvolution()
{
    TestKernel();
    TestConvolverDirect();
    TestConvolverFFT();
    TestConvolverInterpolated();
    std::cout << "passed - convolution" << endl;
}
void TestDelayEffects()
{
    TestDelay();
    std::cout << "passed - delay effects" << endl;
}
void TestSimpleMathematicalOperations()
{
    TestConstant();
    TestAdd();
    TestSubtract();
    TestMultiply();
    TestGain();
    TestMixer();
    TestVariableMixer();
    std::cout << "passed - simple mathematical operations" << endl;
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
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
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
        long long currentTimeInSamples = 0;
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{9.,7.,4.,0.};
            assert(areEqual(output, correctOutput, THRESHOLD));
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
        long long currentTimeInSamples = 0;
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{10.,9.,7.,4.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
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
        
        ConvolverDirect convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{10.,10.,9.,7.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{4.,0.,0.,0.};
            assert(areEqual(output, correctOutput, THRESHOLD));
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
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            assert(areEqual(output, input, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{0,0,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
    }

    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        
        const double sampleRate = 1; //samples per second
        const std::size_t framesPerBuffer = 4;
        
        auto impulseResponse = std::vector<double>{1.,1.,1.};
        
        auto input = std::vector<double>{1.,2.,3.,4.};
        // would rather not pass sr to SampleTable ctor
        auto table = std::make_shared<SampleTable>(input,sampleRate);
        SharedSource inputTable = std::make_shared<TabPlay>(table,false);
        
        ConvolverFFT convolver(impulseResponse, inputTable);
        convolver.PrepareToPlay(sampleRate, framesPerBuffer);
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{1.,3.,6.,9.};
            assert(output.size() == correctOutput.size());
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{7.,4.,0,0};
            assert(areEqual(output, correctOutput, THRESHOLD));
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
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{10.,9.,7.,4.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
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
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{1.,3.,6.,10.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{10.,10.,9.,7.};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            auto output = convolver.out( currentTimeInSamples++ );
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
        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{0,1,2,3};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // back to the first IR (0)
            convolver.AddNewImpulseResponse(impulseResponse1);
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{4,3,2,1};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // stay on first IR
            convolver.AddNewImpulseResponse(impulseResponse1);
            auto output = convolver.out( currentTimeInSamples++ );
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

        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{0,1,3,5};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // back to the first IR (silence) for both IRs
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.AddNewImpulseResponse(impulseResponse1);
            auto output = convolver.out( currentTimeInSamples++ );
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

        long long currentTimeInSamples = 0;
        {
            auto output = convolver.out( currentTimeInSamples++ );
            auto correctOutput = std::vector<double>{4,18,38,80};
            assert(areEqual(output, correctOutput, THRESHOLD));
        }
        {
            // usage of shorter impulse should not result in
            // deletion of history from internal buffer "extra"
            convolver.AddNewImpulseResponse(impulseResponse1);
            convolver.AddNewImpulseResponse(impulseResponse1);

            auto output = convolver.out( currentTimeInSamples++ );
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
        
        long long currentTimeInSamples = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {8,23,52,41},
            {34,31,52,41},
            {26,8,0,0}
        };
        for( auto const & currentOutput : correctOutputs )
        {
            auto const & output = convolver.out( currentTimeInSamples++ );
            assert( areEqual( output, currentOutput, THRESHOLD ) );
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

        long long currentTimeInSamples = 0;
        auto correctOutputs = std::vector<std::vector<double>>
        {
            {0,3,10},
            {21,32,43},
            {36,20,0}
        };
        for( auto const & currentOutput : correctOutputs )
        {
            auto const & output = convolver.out( currentTimeInSamples++ );
            assert( areEqual( output, currentOutput, THRESHOLD ) );
        }
    }
}
void TestKernel(){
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

void TestFilters()
{
    TestLowpassFilter();
    TestHighpassFilter();
    cout << "passed - filters" << endl;
}
void TestLowpassFilter()
{
    /*
    
     worked out in Matlab:
     
     f = 0.1592 = 1/(2*pi)
     RC = 1
     sr = 1
     alpha = 0.5000
     x = 0    32    64    96    64    32
     y = 0    16    40    68    66    49
     fpb = 3
     buffers = 2
    
     */

    const double gain = 1.0;
    const double frequency = 1./(2.*M_PI);
    const size_t framesPerBuffer = 3;
    const double sampleRate = 1; //samples per second
    
    auto input = std::vector<double>{0, 32, 64, 96, 64, 32};
    auto correctOutput = std::vector<double>{0, 16, 40, 68, 66, 49};

    SharedSampleTable table = std::make_shared<SampleTable>(input,sampleRate);
    SharedSource inputTable = std::make_shared<TabPlay>(table,false);
    
    SharedSource lpf = std::make_shared<LowpassFilter>(frequency,gain,inputTable);
    lpf->PrepareToPlay(sampleRate, framesPerBuffer);
    
    //test handling of history by requesting more than one buffer
    long long currentTimeInSamples = -1;
    auto out = lpf->out( ++currentTimeInSamples );
    auto out2 = lpf->out( ++currentTimeInSamples );

    //concatenate output buffers
    out.insert( out.end(), out2.begin(), out2.end() );

    if( out != correctOutput)
    {
        for( auto const & eachSample : out)
        {
            cout << eachSample << " ";
        }
        cout << endl;
        for( auto const & eachSample : correctOutput)
        {
            cout << eachSample << " ";
        }
        cout << endl;
    }

    assert(areEqual(out, correctOutput, THRESHOLD));
}
void TestHighpassFilter()
{
    /*
     worked out in Matlab:
     f = 0.1592 = 1/(2*pi)
     RC = 1
     sr = 1
     alpha = 0.5000
     x = 0    32    64    96    64    32
     y = 0    16    24    28    -2    -17
     fpb = 3
     buffers = 2
     */
    const double gain = 1.0;
    const double frequency = 1./(2.*M_PI);
    const size_t framesPerBuffer = 3;
    const double sampleRate = 1; //samples per second
    
    auto input = std::vector<double>{0, 32, 64, 96, 64, 32};
    auto correctOutput = std::vector<double>{0, 16, 24, 28, -2, -17};
    
    SharedSampleTable table = std::make_shared<SampleTable>(input,sampleRate);
    SharedSource inputTable = std::make_shared<TabPlay>(table,false);
    
    SharedSource hpf = std::make_shared<HighpassFilter>(frequency,gain,inputTable);
    hpf->PrepareToPlay(sampleRate, framesPerBuffer);
    
    //test handling of history by requesting more than one buffer
    long long currentTimeInSamples = 0;
    auto out = hpf->out( currentTimeInSamples++ );
    auto out2 = hpf->out( currentTimeInSamples++ );
    
    //concatenate output buffers
    out.insert( out.end(), out2.begin(), out2.end() );
    if( out != correctOutput)
    {
        for( auto const & eachSample : out)
        {
            cout << eachSample << " ";
        }
        cout << endl;
        for( auto const & eachSample : correctOutput)
        {
            cout << eachSample << " ";
        }
        cout << endl;
    }
    
    assert(areEqual(out, correctOutput, THRESHOLD));
}

void TestArrayWrapper()
{
    const float input[] = {1.0,2.0,3.0,4.0};
    ArrayWrapper aw;
    const double samplingRate = 48000;
    const size_t framesPerBuffer = 4;
    aw.PrepareToPlay( samplingRate, framesPerBuffer );
    aw.LoadArray( input, framesPerBuffer );
    auto output = aw.out( 0 );

    for(size_t i=0; i < output.size(); ++i)
    {
        assert( areEqual(output.at(i), input[i], THRESHOLD) );
    }
}

void TestSampling()
{
    TestTabPlay();
    TestWritableTable();
    TestSampleTable();
    cout << "passed - sampling" << endl;
}
void TestTabPlay()
{
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    {
        //one shot (so zeros after table runs out)
        auto correctOutput = std::vector<double>{5,10,15,20,0,0,0,0};
        SharedSource tabPlay = std::make_shared<TabPlay>(table,false); //one shot
        
        Gain gain(multiplier, tabPlay);
        gain.PrepareToPlay(sampleRate,framesPerBuffer);
        
        long long currentTimeInSamples = 0;
        auto output = gain.out( currentTimeInSamples++ );
        auto output2 = gain.out( currentTimeInSamples++ );
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        //looping so plays twice
        auto correctOutput = std::vector<double>{5,10,15,20,5,10,15,20};
        SharedSource tabPlay = std::make_shared<TabPlay>(table,true); //one shot
        
        Gain gain(multiplier, tabPlay);
        gain.PrepareToPlay(sampleRate,framesPerBuffer);
        auto output = gain.out( 0 );
        gain.ResetVisitedStatus();
        auto output2 = gain.out( 0 );
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    
}
void TestWritableTable(){
    const std::vector<double> input = {0,0,0,0,1,1,1,1};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++){
        assert(areEqual(table.amplitudeViaSample(i), input.at(i), THRESHOLD));
    }
}
void TestSampleTable(){

    // test SampleTable from vector
    const double tableSampleRate = 2;
    SampleTable sampleTable({1.,2.,3.,4.}, tableSampleRate);

    assert(areEqual(sampleTable.amplitudeViaPhase(0), 1., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.25), 2., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.50), 3., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.75), 4., THRESHOLD));

    assert(areEqual(sampleTable.amplitudeViaPhase(0.125), 1.5, THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.375), 2.5, THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.625), 3.5, THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.875), 2.5, THRESHOLD));

    assert(areEqual(sampleTable.amplitudeViaSample(0), 1., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaSample(1), 2., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaSample(2), 3., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaSample(3), 4., THRESHOLD));

    //test loading SampleTable with std::string and char[]
}

void TestAdd(){
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer,a+b);
    
    auto add = std::make_shared<Add>(A,B);
    add->PrepareToPlay(NULL, framesPerBuffer);
    
    auto output = add->out( 0 ); //no need to reset
    assert(areEqual(output, correctResult, THRESHOLD));
}
void TestConstant(){

    //Since Constant is always a leaf node (no input) only output,
    //there is no need to test feedback. Also, no streaming (variable)
    //input parameters.

    //Any need to test ResetVisitedStatus?

    //pick randomly instead
    const double a = -212128798.987987;
    
    const size_t framesPerBuffer = 128;
    auto correctResult = std::vector<double>(framesPerBuffer,a);
    auto incorrectResult = std::vector<double>(framesPerBuffer,a*2);
    
    SharedSource constant = std::make_shared<Constant>(a);
    constant->PrepareToPlay(NULL, framesPerBuffer);

    auto output = constant->out( 0 ); //no need to reset
    
    assert(areEqual(output, correctResult, THRESHOLD));
    assert(!areEqual(output, incorrectResult, THRESHOLD));
}
void TestMixer(){
    const auto gains = std::vector<double>{2,3,4};
    const auto inputs = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12}
    };
    
    auto correctOutput = std::vector<double>{53,62,71,80};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    Mixer mixer;
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
        mixer.AddSource(tabPlayer,gains[i]);
    }
    
    mixer.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = mixer.out( 0 );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestVariableMixer(){
    const auto gains = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {2,4,6,8},
        {1,3,5,7}
    };
    const auto inputs = std::vector<std::vector<double>>
    {
        {1,2,3,4},
        {5,6,7,8},
        {9,10,11,12}
    };
    //   1   4   9  16
    //+ 10  24  42  64
    //+  9  30  55  84
    //= 20  58 106 164
    auto correctOutput = std::vector<double>{20,58,106,164};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    VariableMixer mixer;
    
    // add inputs
    for (size_t i = 0; i < inputs.size(); i++)
    {
        auto gain = std::make_shared<SampleTable>(gains[i],sampleRate);
        SharedSource gainPlayer = std::make_shared<TabPlay>(gain,false);
        
        auto table = std::make_shared<SampleTable>(inputs[i],sampleRate);
        SharedSource tabPlayer = std::make_shared<TabPlay>(table,false);
    
        mixer.AddSource(tabPlayer,gainPlayer);
    }
    
    mixer.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = mixer.out( 0 );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestMultiply(){
    auto a = std::vector<double>{1.,2.,3.,4.};
    auto b = std::vector<double>{5.,6.,7.,8.};
    auto correctOutput = std::vector<double>{5.,12.,21.,32.};

    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table1 = std::make_shared<SampleTable>(a,sampleRate);
    auto table2 = std::make_shared<SampleTable>(b,sampleRate);

    SharedSource tabPlay1 = std::make_shared<TabPlay>(table1,false);
    SharedSource tabPlay2 = std::make_shared<TabPlay>(table2,false);

    Multiply product(tabPlay1,tabPlay2);
    product.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = product.out( 0 );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestGain(){
    auto a = std::vector<double>{1,2,3,4};
    const double multiplier = 5;
    auto correctOutput = std::vector<double>{5,10,15,20};
    
    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = 4;
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false);

    Gain gain(multiplier, tabPlay);
    gain.PrepareToPlay(sampleRate,framesPerBuffer);
    auto output = gain.out( 0 );
    
    assert(areEqual(output, correctOutput, THRESHOLD));
}
void TestSubtract(){
    
    //draw randomly
    const double a = 3232.323254;
    const double b = -0.323232;
    
    const size_t framesPerBuffer = 128;
    
    SharedSource A = std::make_shared<Constant>(a);
    SharedSource B = std::make_shared<Constant>(b);
    
    auto correctResult = std::vector<double>(framesPerBuffer, a - b);
    
    auto difference = std::make_shared<Subtract>(A,B);
    difference->PrepareToPlay(NULL, framesPerBuffer);
    
    auto output = difference->out( 0 ); //no need to reset
    assert(areEqual(output, correctResult, THRESHOLD));
}

void TestDelay(){
    //arbitrary. use same rate for SampleTable.
    const double sampleRate = 1;
    const size_t framesPerBuffer = 4;
    
    //delay input impulse by a sample
    const double delayTime = 1./sampleRate;
    auto impulse = std::vector<double>{1,0,0,0};
    auto correctOutput = std::vector<double>{0,1,0,0};
    
    auto table = std::make_shared<SampleTable>(impulse,sampleRate);
    SharedSource tabPlay = std::make_shared<TabPlay>(table,false); //one shot
    SharedSource delay
    = std::make_shared<Delay>(delayTime,tabPlay);
    
    delay->PrepareToPlay(sampleRate, framesPerBuffer);
    auto output = delay->out( 0 );
    assert(areEqual(output, correctOutput, THRESHOLD));
}
