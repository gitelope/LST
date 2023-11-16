
#ifndef SquareRoot_Tests_hpp
#define SquareRoot_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/SquareRoot.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <cassert>

void TestSquareRoot (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        const auto input = std::vector<double>
        {
            1,
            4,
            9,
            16,
            25
        };
        const auto correctOutput = std::vector<double>
        {
            1,
            2,
            3,
            4,
            5
        };

        const double sampleRate = 1; // arbitrary choice
        const size_t framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay wavetablePlayer(table,false);
        SquareRoot sqrt(wavetablePlayer);

        GraphManager graphManager(sqrt);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"SquareRoot - full block");
    }
    {
        const size_t blockSize = 8;
        const size_t partialBlockSize = 3;
        LookupTable table
        {
            std::vector<double>{1,4,9,16,25,36,49,64,81,100,121},
            lst::InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        SquareRoot sqrt {tabPlayer};
        GraphManager graphManager {sqrt};
        graphManager.PrepareToPlay (0, blockSize);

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
