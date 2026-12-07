// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Constant_Tests_hpp
#define Constant_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/Constant.hpp>

//Since Constant is always a leaf node (no input) only output,
//there is no need to test feedback. Also, no streaming (variable)
//input parameters.

void TestConstant (TestLog & log, const double threshold)
{
    {
        const double a = 42;

        const int framesPerBuffer = 128;
        const Buffer correctResult (framesPerBuffer, a);

        Constant constant(a);

        GraphManager graphManager(constant);
        graphManager.PrepareToPlay (1, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctResult, threshold),"Constant - full block requested");
    }
    {
        const double c = 42;
        const int framesPerBuffer = 6;
        const int samplesRequested = 4;

        Constant constant (c);

        GraphManager graphManager (constant);
        graphManager.PrepareToPlay (1, framesPerBuffer);

        // partial block
        bool result1 = true;
        {
            const auto output = graphManager.out (1, samplesRequested);
            for (int i = 0; i < samplesRequested; ++i)
            {
                if (output[i] != c) result1 = false;
            }
        }
        // full block
        const bool result2 = areEqual (graphManager.out (),
                                       Buffer (framesPerBuffer, c),
                                       threshold);

        log.Record (result1 && result2, "Constant - partial block, full block");
    }
}

#endif
