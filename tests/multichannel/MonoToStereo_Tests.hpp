
#ifndef MonoToStereo_Tests_hpp
#define MonoToStereo_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestMonoToStereo (TestLog & log, const double threshold)
{
    const lst::Buffer input {1,2,3,4};
    const lst::Buffer correctOutput {1,1, 2,2, 3,3, 4,4};

    const double sampleRate = 1; // arbitrary choice
    const int framesPerBuffer = input.size();

    lst::LookupTable inputTable {input, lst::InterpolationStrategy::linear};
    lst::TabPlay tabPlay {inputTable, false};

    lst::MonoToStereo monoToStereo {tabPlay};
    lst::GraphManager graphManager {monoToStereo};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    log.Record (areEqual (graphManager.out(), correctOutput, threshold), "MonoToStereo");
}

#endif
