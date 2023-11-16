
#ifndef Gain_Tests_hpp
#define Gain_Tests_hpp

#include <math/Gain.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <cassert>

void TestGain (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        auto a = std::vector<double>{1,2,3,4};
        constexpr double multiplier = 5;
        const auto correctOutput = std::vector<double>{5,10,15,20};

        constexpr double sampleRate = 1; // arbitrary choice
        constexpr size_t framesPerBuffer = 4;

        LookupTable table(a, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false);
        Gain gain(multiplier, tabPlay);

        GraphManager graphManager(gain);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();

        log.Record(areEqual(output, correctOutput, threshold),"Gain - full block");
    }
    {
        constexpr size_t blockSize = 8;
        constexpr size_t partialBlockSize = 3;
        constexpr double gain_ = 2;
        LookupTable table
        {
            std::vector<double>{1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        Gain gain {gain_, tabPlayer};
        GraphManager graphManager {gain};

        graphManager.PrepareToPlay (0, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {2,4,6},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {8,10,12,14,16,18,20,22},
                              threshold),
                    "Gain - partial block, full block");
    }
}

#endif
