
#ifndef Cosine_Tests_hpp
#define Cosine_Tests_hpp

#include <math/Cosine.hpp>
#include <sampling/LookupTable.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <numbers>
#include <cassert>

void TestCosine (TestLog & log, const double threshold)
{
    using namespace lst;
    constexpr double pi {std::numbers::pi};
    {
        const auto input = std::vector<double>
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
        const auto correctOutput = std::vector<double>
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
        const size_t framesPerBuffer = 8;

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay wavetablePlayer(table,false);
        Cosine cosine(wavetablePlayer);

        GraphManager graphManager(cosine);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Cosine - full block");
    }
    {
        constexpr size_t blockSize = 5;
        constexpr size_t partialBlockSize = 3;
        LookupTable table
        {
            std::vector<double>{0, pi/3, pi/2, 2*pi/3, pi, 4*pi/3, 3*pi/2, 5*pi/3},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        Cosine cosine {tabPlayer};
        GraphManager graphManager {cosine};

        graphManager.PrepareToPlay (0, blockSize);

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
