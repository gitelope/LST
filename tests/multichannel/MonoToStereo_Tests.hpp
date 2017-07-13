
#ifndef MonoToStereo_Tests_hpp
#define MonoToStereo_Tests_hpp

#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "MonoToStereo.h"
#include "GraphManager.hpp"

void TestMonoToStereo()
{
    auto a = std::vector<double>{1,2,3,4};
    const auto correctOutput = std::vector<double>{1,1, 2,2, 3,3, 4,4};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = a.size();
    
    LookupTableNew inputTable(a);
    TabPlay tabPlay(&inputTable,false);

    MonoToStereo monoToStereo(&tabPlay);
    GraphManager graphManager(&monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();

    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
