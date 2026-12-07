// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Exponential_Tests_hpp
#define Exponential_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/Exponential.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>

void TestExponential (TestLog & log, const double threshold)
{

    {
        const double sampleRate = 1; // arbitrary choice
        const int framesPerBuffer = 4;

        const double base = 2.;
        LookupTable exponentTable {{5, 6, 7, 9}, InterpolationStrategy::linear};

        const Buffer correctOutput {32, 64, 128, 512};


        TabPlay exponent {exponentTable, false};

        Exponential exponential {base, exponent};

        GraphManager graphManager {exponential};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "Exponential - full block");
    }
    {
        const int blockSize = 8;
        const int partialBlockSize = 3;

        const double base = 3;

        LookupTable exponentTable
        {
            Buffer {1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };

        assert (exponentTable.size() == blockSize + partialBlockSize);

        TabPlay exponent {exponentTable, false};

        Exponential exponential {base, exponent};
        GraphManager graphManager {exponential};

        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {3, 9, 27},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {81, 243, 729, 2187, 6561, 19683, 59049, 177147},
                              threshold),
                    "Exponential - partial block, full block");
    }
}

#endif
