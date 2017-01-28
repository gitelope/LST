
#ifndef ConvolutionTests_hpp
#define ConvolutionTests_hpp

#include "SampleTable.h"
#include "TabPlay.h"

#include "Kernel_Tests.hpp"
#include "ConvolverDirect_Tests.hpp"
#include "ConvolverFFT_Tests.hpp"
#include "ConvolverInterpolated_Tests.hpp"

void TestConvolution()
{
    TestKernel();
    TestConvolverDirect();
    TestConvolverFFT();
    TestConvolverInterpolated();

    std::cout << "passed - convolution" << std::endl;
}

#endif
