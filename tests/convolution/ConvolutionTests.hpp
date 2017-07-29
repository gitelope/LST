
#ifndef ConvolutionTests_hpp
#define ConvolutionTests_hpp

#include "Kernel_Tests.hpp"
#include "ConvolverDirect_Tests.hpp"
#include "ConvolverFFT_Tests.hpp"
#include "ConvolverInterpolated_Tests.hpp"

void TestConvolution(TestLog & log)
{
    TestKernel(log);
    TestConvolverDirect(log);
    TestConvolverFFT(log);
    TestConvolverInterpolated(log);

    std::cout << "passed - convolution" << std::endl;
}

#endif
