// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef AddConstant_Tests_hpp
#define AddConstant_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/AddConstant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <cassert>

void TestAddConstant (TestLog & log, const double threshold)
{

    {
        const auto message = "AddConstant - full buffer";
        LookupTable table
        {
            Buffer {1,2,3,4},
            InterpolationStrategy::linear
        };
        constexpr double constant = -17;

        const Buffer correctResult {-16,-15,-14,-13};

        TabPlay ramp {table, false};
        AddConstant sum (ramp, constant);

        GraphManager graphManager {sum};
        graphManager.PrepareToPlay (1, table.size()); // sample rate not important for this test.

        log.Record (areEqual (graphManager.out(), correctResult, threshold), message);
    }
    {
        const auto message = "AddConstant - partial block, full block";

        const int blockSize = 8;
        const int partialBlockSize = 3;

        constexpr double constant = -2;

        LookupTable table
        {
            Buffer {1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay ramp {table, false};
        AddConstant sum {ramp, constant};
        GraphManager graphManager {sum};
        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {-1, 0, 1},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {2, 3, 4, 5, 6, 7, 8, 9},
                              threshold),
                    message);
    }
    {
        const auto message = "AddConstant - full block, partial block";

        const int blockSize = 8;
        const int partialBlockSize = 3;

        constexpr double constant = -3;

        LookupTable table
        {
            Buffer {1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay ramp {table, false};
        AddConstant sum {ramp, constant};
        GraphManager graphManager {sum};
        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (), // full block
                              {-2, -1, 0, 1, 2, 3, 4, 5},
                              threshold)
                    &&
                    areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {6, 7, 8},
                              partialBlockSize,
                              threshold),
                    message);
    }
}

#endif
