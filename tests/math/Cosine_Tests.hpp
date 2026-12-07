// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Cosine_Tests_hpp
#define Cosine_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/constants.hpp>
#include <LST/math/Cosine.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <cassert>

void TestCosine (TestLog & log, const double threshold)
{
    {
        const Buffer input
        {
            0,
            pi/3,
            pi/2,
            2*pi/3,
            pi,
            4*pi/3,
            3*pi/2,
            5*pi/3
        };
        const Buffer correctOutput
        {
            1,
            0.5,
            0,
            -0.5,
            -1,
            -0.5,
            0,
            0.5
        };

        const double sampleRate = 1; // arbitrary choice
        const int framesPerBuffer = 8;

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay wavetablePlayer(table,false);
        Cosine cosine(wavetablePlayer);

        GraphManager graphManager(cosine);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Cosine - full block");
    }
    {
        constexpr int blockSize = 5;
        constexpr int partialBlockSize = 3;
        LookupTable table
        {
            Buffer {0, pi/3, pi/2, 2*pi/3, pi, 4*pi/3, 3*pi/2, 5*pi/3},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        Cosine cosine {tabPlayer};
        GraphManager graphManager {cosine};

        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {1, 0.5, 0,},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {-0.5, -1, -0.5, 0, 0.5},
                              threshold),
                    "Cosine - partial block, full block");
    }
}

#endif
