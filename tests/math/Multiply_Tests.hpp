// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Multiply_Tests_hpp
#define Multiply_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/Multiply.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>

void TestMultiply (TestLog & log, const double threshold)
{
    
    {
        const double sampleRate = 1; // arbitrary choice
        const int framesPerBuffer = 4;

        LookupTable table1 {{1, 2, 3, 4}, InterpolationStrategy::linear};
        LookupTable table2 {{5, 6, 7, 8}, InterpolationStrategy::linear};
        const Buffer correctOutput {5,12,21,32};

        TabPlay tabPlay1 {table1, false};
        TabPlay tabPlay2 {table2, false};

        Multiply product {tabPlay1, tabPlay2};

        GraphManager graphManager {product};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold),"Multiply - full block");
    }
    {
        const int blockSize = 8;
        const int partialBlockSize = 3;
        LookupTable table
        {
            Buffer {1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        Multiply multiply {tabPlayer, tabPlayer};
        GraphManager graphManager {multiply};

        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {1,4,9},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {16,25,36,49,64,81,100,121},
                              threshold),
                    "Multiply - partial block, full block");
    }
}

#endif
