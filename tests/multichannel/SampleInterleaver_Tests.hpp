
#ifndef SampleInterleaver_Tests_hpp
#define SampleInterleaver_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <multichannel/SampleInterleaver.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestSampleInterleaver (TestLog & log, const double threshold)
{
    LookupTable table1 {{1,3,5,7}, InterpolationStrategy::linear};
    LookupTable table2 {{2,4,6,8}, InterpolationStrategy::linear};
    const Buffer correctOutput {1,2,3,4,5,6,7,8};

    const double sampleRate = 1; //arbitrary
    const int framesPerBuffer = table1.size();

    TabPlay tabPlay1 {table1, false};
    TabPlay tabPlay2 {table2, false};

    const double gain = 1.;
    SampleInterleaver sampleInterleaver {gain};
    sampleInterleaver.AddInput (tabPlay1);
    sampleInterleaver.AddInput (tabPlay2);

    GraphManager graphManager {sampleInterleaver};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    log.Record (areEqual (graphManager.out(), correctOutput, threshold), "SampleInterleaver");
}

#endif
