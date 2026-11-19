
#ifndef ConvolutionTests_hpp
#define ConvolutionTests_hpp

#include "ConvolverDirect_Tests.hpp"
#include "ConvolverFFT_Tests.hpp"

void TestConvolution (TestLog & log)
{
    TestConvolverDirect (log, 0);
    TestConvolverFFT (log, 1e-14);
}

#endif
