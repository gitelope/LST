
#ifndef Sine_Tests_hpp
#define Sine_Tests_hpp

#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "Sine.hpp"
#include "GraphManager.hpp"

void TestSine()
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

    LookupTableNew table(input);
    TabPlay wavetablePlayer(&table,false);
    Sine sine(&wavetablePlayer);

    GraphManager graphManager(&sine);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    assert(areEqual(graphManager.out(), correctOutput, THRESHOLD));
}

#endif
