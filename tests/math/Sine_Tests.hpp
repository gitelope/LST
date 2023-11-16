
#ifndef Sine_Tests_hpp
#define Sine_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Sine.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <numbers>
#include <cassert>

void TestSine (TestLog & log, const double threshold)
{
    using namespace lst;
    const double pi = std::numbers::pi;
    {
        const auto input = std::vector<double>
        {
            0,
            pi/6,
            pi/2,
            5*pi/6,
            pi,
            7*pi/6,
            3*pi/2,
            11*pi/6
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
        TabPlay wavetablePlayer(table,false);
        Sine sine(wavetablePlayer);

        GraphManager graphManager(sine);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Sine - full block");
    }
    {
        constexpr size_t blockSize = 5;
        constexpr size_t partialBlockSize = 3;
        LookupTable table
        {
            std::vector<double>
            {
                0,
                pi/6,
                pi/2,
                5*pi/6,
                pi,
                7*pi/6,
                3*pi/2,
                11*pi/6
            },
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        Sine sine {tabPlayer};
        GraphManager graphManager {sine};

        graphManager.PrepareToPlay (0, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {0, 0.5, 1},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {0.5, 0, -0.5, -1., -0.5},
                              threshold),
                    "Sine - partial block, full block");
    }
}

#endif
