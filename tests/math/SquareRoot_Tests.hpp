
#ifndef SquareRoot_Tests_hpp
#define SquareRoot_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/SquareRoot.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestSquareRoot (TestLog & log, const double threshold)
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

    lst::LookupTable table(input, lst::InterpolationStrategy::linear);
    lst::TabPlay wavetablePlayer(table,false);
    lst::SquareRoot sqrt(wavetablePlayer);

    lst::GraphManager graphManager(sqrt);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    log.Record(areEqual(graphManager.out(), correctOutput, threshold),"SquareRoot");
}

#endif
