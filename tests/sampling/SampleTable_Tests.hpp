
#ifndef SampleTable_Tests_hpp
#define SampleTable_Tests_hpp

#include "SampleTable.h"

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
    
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(0), 1., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(1), 2., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(2), 3., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(3), 4., THRESHOLD));
    
    //test loading SampleTable with std::string and char[]
}

#endif
