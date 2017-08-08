
#ifndef SquareRoot_Tests_hpp
#define SquareRoot_Tests_hpp

#include "LookupTable.hpp"
#include "TabPlay.h"
#include "SquareRoot.hpp"
#include "GraphManager.hpp"

void TestSquareRoot(TestLog & log)
{
    const auto input = std::vector<double>
    {
        1.,
        4.,
        9.,
        16.,
        25.
    };
    const auto correctOutput = std::vector<double>
    {
        1.,
        2.,
        3.,
        4.,
        5.
    };

    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = input.size();

    LookupTable table(input, InterpolationStrategy::linear);
    TabPlay wavetablePlayer(&table,false);
    SquareRoot sqrt(&wavetablePlayer);

    GraphManager graphManager(&sqrt);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    log.Record(areEqual(graphManager.out(), correctOutput, THRESHOLD),"SquareRoot");
}

#endif
