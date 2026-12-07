// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Subtract_Tests_hpp
#define Subtract_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/Subtract.hpp>
#include <cassert>

void TestSubtract (TestLog & log, const double threshold)
{
    
    {
        //draw randomly
        const double a = 3232.323254;
        const double b = -0.323232;

        const int framesPerBuffer = 128;

        Constant A {a};
        Constant B {b};

        const Buffer correctResult (framesPerBuffer, a - b);

        Subtract difference {A,B};

        GraphManager graphManager {difference};
        graphManager.PrepareToPlay (1, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctResult, threshold), "Subtract - full block");
    }
    {
        const int blockSize = 8;
        const int partialBlockSize = 3;

        LookupTable a {{1,4,9,16,25,36,49,64,81,100,121}, InterpolationStrategy::linear};
        LookupTable b {{1,2,3, 4, 5, 6, 7, 8, 9, 10, 11}, InterpolationStrategy::linear};
        assert (a.size() == blockSize + partialBlockSize);
        assert (b.size() == blockSize + partialBlockSize);

        TabPlay A {a, false};
        TabPlay B {b, false};
        Subtract subtract {A, B};
        GraphManager graphManager {subtract};
        graphManager.PrepareToPlay (1, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {0,2,6},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {12,20,30,42,56,72,90,110},
                              threshold),
                    "Subtract - patial block, full block");
    }
}

#endif
