
#ifndef MonoToStereo_Tests_hpp
#define MonoToStereo_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestMonoToStereo (TestLog & log, const double threshold)
{
    auto a = std::vector<double>{1,2,3,4};
    const auto correctOutput = std::vector<double>{1,1, 2,2, 3,3, 4,4};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = a.size();
    
    lst::LookupTable inputTable(a, lst::InterpolationStrategy::linear);
    lst::TabPlay tabPlay(inputTable,false);

    lst::MonoToStereo monoToStereo(tabPlay);
    lst::GraphManager graphManager(monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();

    log.Record(areEqual(output, correctOutput, threshold),"MonoToStereo");
}

#endif
