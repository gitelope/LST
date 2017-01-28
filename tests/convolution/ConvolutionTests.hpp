
#ifndef ConvolutionTests_hpp
#define ConvolutionTests_hpp

#include "SampleTable.h"
#include "TabPlay.h"

#include "ConvolverDirectTests.hpp"
#include "ConvolverFFTTests.hpp"
#include "ConvolverInterpolatedTests.hpp"
#include "KernelTests.hpp"

void TestConvolution()
{
    TestKernel();
    TestConvolverDirect();
    TestConvolverFFT();
    TestConvolverInterpolated();

    std::cout << "passed - convolution" << std::endl;
}

#endif
