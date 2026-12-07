// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef BufferConcatenator_Tests_hpp
#define BufferConcatenator_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/multichannel/BufferConcatenator.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>

void TestBufferConcatenator (TestLog & log, const double threshold)
{
    
    {
        const Buffer A { 1,  2,  3,  4,  5};
        const Buffer B { 6,  7,  8,  9, 10};
        const Buffer C {11, 12, 13, 14, 15};

        Buffer AB {A};
        AB.append (B);

        Buffer ABC {AB};
        ABC.append (C);

        const int blockSize = A.size();

        LookupTable tableA {A, InterpolationStrategy::linear};
        LookupTable tableB {B, InterpolationStrategy::linear};
        LookupTable tableC {C, InterpolationStrategy::linear};

        TabPlay tabPlayA {tableA, false};
        TabPlay tabPlayB {tableB, false};
        TabPlay tabPlayC {tableC, false};

        {
            BufferConcatenator bufferConcatenator {{&tabPlayA}};

            GraphManager graphManager {bufferConcatenator};
            graphManager.PrepareToPlay (1, blockSize);
            log.Record (areEqual (graphManager.out(), A, threshold), "BufferConcatenator - one channel combined");
        }
        {
            BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB}};

            GraphManager graphManager {bufferConcatenator};
            graphManager.PrepareToPlay (1, blockSize);
            log.Record (areEqual (graphManager.out(), AB, threshold), "BufferConcatenator - two channels combined");
        }
        {
            BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB, &tabPlayC}};

            GraphManager graphManager {bufferConcatenator};
            graphManager.PrepareToPlay (1, blockSize);
            log.Record (areEqual (graphManager.out(), ABC, threshold), "BufferConcatenator - three channels combined");
        }
    }
    {
        const Buffer A { 1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11};
        const Buffer B {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22};
        const Buffer correctStereoOutput1
        {
            1 , 2, 3, 0,0,0,0,0,
            12,13,14, 0,0,0,0,0

        };
        const Buffer correctStereoOutput2
        {
             4, 5, 6, 7, 8, 9,10,11,
            15,16,17,18,19,20,21,22
        };
        constexpr int blockSize = 8;
        constexpr int partialBlockSize = 3;
        assert (blockSize + partialBlockSize == A.size());

        LookupTable tableA {A, InterpolationStrategy::linear};
        LookupTable tableB {B, InterpolationStrategy::linear};

        TabPlay tabPlayA {tableA, false};
        TabPlay tabPlayB {tableB, false};

        BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB}};

        GraphManager graphManager {bufferConcatenator};
        graphManager.PrepareToPlay (1, blockSize);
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
