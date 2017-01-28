
#ifndef SamplingTests_hpp
#define SamplingTests_hpp

#include "WritableTable.h"
#include "SampleTable.h"
#include "TabPlay.h"

void TestSampling();
void TestWritableTable();
void TestTabPlay();
void TestSampleTable();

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

#endif
