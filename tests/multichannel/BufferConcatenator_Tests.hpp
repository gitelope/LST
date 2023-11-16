
#ifndef BufferConcatenator_Tests_hpp
#define BufferConcatenator_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <multichannel/BufferConcatenator.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <cassert>

void TestBufferConcatenator (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        const std::vector<double> A { 1,  2,  3,  4,  5};
        const std::vector<double> B { 6,  7,  8,  9, 10};
        const std::vector<double> C {11, 12, 13, 14, 15};

        auto AB = std::vector<double>{};
        auto ABC = std::vector<double>{};

        AB.reserve (A.size() + B.size());
        AB.insert (AB.end(), A.begin(), A.end());
        AB.insert (AB.end(), B.begin(), B.end());

        ABC.reserve (AB.size() + C.size());
        ABC.insert (ABC.end(), AB.begin(), AB.end());
        ABC.insert (ABC.end(), C.begin(), C.end());

        const size_t blockSize = A.size();

        LookupTable tableA {A, InterpolationStrategy::linear};
        LookupTable tableB {B, InterpolationStrategy::linear};
        LookupTable tableC {C, InterpolationStrategy::linear};

        TabPlay tabPlayA {tableA, false};
        TabPlay tabPlayB {tableB, false};
        TabPlay tabPlayC {tableC, false};

        {
            BufferConcatenator bufferConcatenator {{&tabPlayA}};

            GraphManager graphManager {bufferConcatenator};
            graphManager.PrepareToPlay (0, blockSize);
            log.Record (areEqual (graphManager.out(), A, threshold), "BufferConcatenator - one channel combined");
        }
        {
            BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB}};

            GraphManager graphManager {bufferConcatenator};
            graphManager.PrepareToPlay (0, blockSize);
            log.Record (areEqual (graphManager.out(), AB, threshold), "BufferConcatenator - two channels combined");
        }
        {
            BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB, &tabPlayC}};

            GraphManager graphManager {bufferConcatenator};
            graphManager.PrepareToPlay (0, blockSize);
            log.Record (areEqual (graphManager.out(), ABC, threshold), "BufferConcatenator - three channels combined");
        }
    }
    {
        const std::vector<double> A { 1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11};
        const std::vector<double> B {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22};
        const std::vector<double> correctStereoOutput1
        {
            1 , 2, 3, 0,0,0,0,0,
            12,13,14, 0,0,0,0,0

        };
        const std::vector<double> correctStereoOutput2
        {
             4, 5, 6, 7, 8, 9,10,11,
            15,16,17,18,19,20,21,22
        };
        constexpr size_t blockSize = 8;
        constexpr size_t partialBlockSize = 3;
        assert (blockSize + partialBlockSize == A.size());

        LookupTable tableA {A, InterpolationStrategy::linear};
        LookupTable tableB {B, InterpolationStrategy::linear};

        TabPlay tabPlayA {tableA, false};
        TabPlay tabPlayB {tableB, false};

        BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB}};

        GraphManager graphManager {bufferConcatenator};
        graphManager.PrepareToPlay (0, blockSize);
        log.Record (areEqual (graphManager.out (1,partialBlockSize), // partial block
                              correctStereoOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctStereoOutput2,
                              threshold)
                    ,
                    "BufferConcatenator - partial block, full block");
    }
}

#endif
