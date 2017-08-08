
#ifndef Sine_Tests_hpp
#define Sine_Tests_hpp

#include "LookupTable.hpp"
#include "TabPlay.h"
#include "Sine.hpp"
#include "GraphManager.hpp"

void TestSine(TestLog & log)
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

    LookupTable table(input, InterpolationStrategy::linear);
    TabPlay wavetablePlayer(&table,false);
    Sine sine(&wavetablePlayer);

    GraphManager graphManager(&sine);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    log.Record(areEqual(graphManager.out(), correctOutput, THRESHOLD),"Sine");
}

#endif
