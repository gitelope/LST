// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ConvolutionTests_hpp
#define ConvolutionTests_hpp

#include "ConvolverDirect_Tests.hpp"
#include "ConvolverFFT_Tests.hpp"

void TestConvolution (TestLog & log)
{
    TestConvolverDirect (log, 0);
    TestConvolverFFT (log, 1e-14, 3e-13); // the second is for the partial-block test
}

#endif
