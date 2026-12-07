// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Sine_Tests_hpp
#define Sine_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/constants.hpp>
#include <LST/math/Sine.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>

void TestSine (TestLog & log, const double threshold)
{
    {
        const Buffer input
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
        const Buffer correctOutput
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
        const int framesPerBuffer = 8;

        LookupTable table {input, InterpolationStrategy::linear};
        TabPlay wavetablePlayer {table,false};
        Sine sine {wavetablePlayer};

        GraphManager graphManager {sine};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "Sine - full block");
    }
    {
        constexpr int blockSize = 5;
        constexpr int partialBlockSize = 3;
        LookupTable table
        {
            Buffer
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

        graphManager.PrepareToPlay (1, blockSize);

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
