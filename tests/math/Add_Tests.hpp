
#ifndef Add_Tests_hpp
#define Add_Tests_hpp

#include <math/Add.hpp>
#include <math/Constant.hpp>
#include <sampling/LookupTable.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <cassert>

void TestAdd (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        const double a = 19;
        const double b = 23;

        const int blockSize = 128;

        Constant A (a);
        Constant B (b);

        const Buffer correctResult (blockSize, a+b);

        Add add (A, B);

        GraphManager graphManager {add};
        graphManager.PrepareToPlay (0, blockSize); // sample rate not important for this test.

        log.Record (areEqual (graphManager.out(), correctResult, threshold), "Add two constants.");
    }
    {
        const int blockSize = 8;
        const int partialBlockSize = 3;
        LookupTable table
        {
            Buffer {1,2,3,4,5,6,7,8,9,10,11},
            lst::InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        Add add {tabPlayer, tabPlayer};
        GraphManager graphManager {add};
        graphManager.PrepareToPlay (0, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {2,4,6},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {8,10,12,14,16,18,20,22},
                              threshold),
                    "Add - partial block, full block");
    }
}

#endif
