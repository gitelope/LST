
#ifndef Sine_Tests_hpp
#define Sine_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Sine.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestSine (TestLog & log, const double threshold)
{
    const auto input = std::vector<double>
    {
        0.,
        M_PI / 6.,
        M_PI / 2.,
        5.*M_PI / 6.,
        M_PI,
        7.*M_PI / 6.,
        3.*M_PI / 2.,
        11.*M_PI / 6.
    };
    const auto correctOutput = std::vector<double>
    {
        0.,
        0.5,
        1.,
        0.5,
        0,
        -0.5,
        -1.,
        -0.5
    };

    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = 8;

    lst::LookupTable table(input, lst::InterpolationStrategy::linear);
    lst::TabPlay wavetablePlayer(table,false);
    lst::Sine sine(wavetablePlayer);

    lst::GraphManager graphManager(sine);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Sine");
}

#endif
