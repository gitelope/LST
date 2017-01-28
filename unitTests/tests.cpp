

#include <iostream>
using std::cout; using std::endl;

#include <cassert>
#include <vector>
#include <memory>

// if comparing essentially integers,
// this one-size-fits-all threshold should be fine
const double THRESHOLD = 1e-10;
bool areEqual(std::vector<double> const & a, std::vector<double> const & b, double threshold);
bool areEqual(double a, double b, double threshold);

// convolution
#include "ConvolutionTests.hpp"
#include "MathTests.hpp"

#include "Source.h"
#include "WritableTable.h"
#include "SampleTable.h"
#include "ArrayWrapper.h"
#include "TabPlay.h"
#include "LowpassFilter.h"
#include "HighpassFilter.h"
#include "Delay.h"



void TestDelayEffects();
void TestDelay();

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

int main(int argc, const char * argv[])
{
    
    TestConvolution();
    TestDelayEffects();
    TestFilters();
    TestMath();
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

void TestDelayEffects()
{
    TestDelay();
    std::cout << "passed - delay effects" << endl;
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
    long long tick = 0;
    auto out = hpf->out( tick++ * framesPerBuffer );
    auto out2 = hpf->out( tick++ * framesPerBuffer );
    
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

    long long tick = 0;
    auto output = aw.out( tick++ * framesPerBuffer );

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

    const double sampleRate = 1; //arbitrary. use same rate for SampleTable.
    const size_t framesPerBuffer = a.size();
    
    auto table = std::make_shared<SampleTable>(a,sampleRate);
    
    {
        //one shot (so zeros after table runs out)
        auto correctOutput = std::vector<double>{1,2,3,4,0,0,0,0};
        const bool repeat = false; //one shot
        TabPlay tabPlay(table,repeat);

        tabPlay.PrepareToPlay(sampleRate,framesPerBuffer);
        
        long long tick = 0;
        auto output = tabPlay.out( tick++ * framesPerBuffer );
        auto output2 = tabPlay.out( tick++ * framesPerBuffer );

        output.insert(output.end(), output2.begin(), output2.end());

        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        //looping so plays twice
        auto correctOutput = std::vector<double>{1,2,3,4,1,2,3,4};
        const bool repeat = true; // looping on
        TabPlay tabPlay(table,repeat);

        tabPlay.PrepareToPlay(sampleRate,framesPerBuffer);
        long long tick = 0;
        auto output = tabPlay.out( tick++ * framesPerBuffer );
        auto output2 = tabPlay.out( tick++ * framesPerBuffer );
        
        output.insert(output.end(), output2.begin(), output2.end());
        
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    
}
void TestWritableTable()
{
    const std::vector<double> input = {0,0,0,0,1,1,1,1};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++)
    {
        assert(areEqual(table.amplitudeViaSample(i), input.at(i), THRESHOLD));
    }
}
void TestSampleTable()
{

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



void TestDelay()
{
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

    long long tick = 0;
    auto output = delay->out( tick++ * framesPerBuffer );
    assert(areEqual(output, correctOutput, THRESHOLD));
}
