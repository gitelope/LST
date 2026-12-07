// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef SquareRoot_Tests_hpp
#define SquareRoot_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/SquareRoot.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>
#include <cmath>

void TestSquareRoot (TestLog & log, const double threshold)
{
    
    {
        const Buffer input
        {
            1,
            4,
            9,
            16,
            25
        };
        const Buffer correctOutput
        {
            1,
            2,
            3,
            4,
            5
        };

        const double sampleRate = 1; // arbitrary choice
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay wavetablePlayer(table,false);
        SquareRoot sqrt(wavetablePlayer);

        GraphManager graphManager(sqrt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"SquareRoot - full block");
    }
    {
        const int blockSize = 8;
        const int partialBlockSize = 3;
        LookupTable table
        {
            Buffer {1,4,9,16,25,36,49,64,81,100,121},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        SquareRoot sqrt {tabPlayer};
        GraphManager graphManager {sqrt};
        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {1,2,3},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {4,5,6,7,8,9,10,11},
                              threshold),
                    "SquareRoot - partial block, full block");
    }
}

#endif
