
#ifndef Kernel_Tests_hpp
#define Kernel_Tests_hpp

#include "lst/Kernel.hpp"

void TestKernel(TestLog & log)
{
    // needs tests for WriteToBufferWithIntegerTimeShift added for zeroth-order interpolation to avoid filtering
    {
        // testing Kernel/Kernel convolution
        
        lst::Kernel a{{1,1,1}, 1};
        lst::Kernel b{{1,1,1}, 1};
        
        // For long string of convolutions,
        // better to appropriately allocate
        // a ahead of time.
        a.ConvolveWith(b);
        lst::Kernel correctResult{{1,2,3,2,1}, 2};

        log.Record(a == correctResult, "Kernel - ConvolveWith() another kernel");
    }
    {
        // no added shift, empty destination
        
        lst::Kernel a{{1,2,3}, 1};
        const double shift = 0;
        auto destination = std::vector<double>{}; // testing with destination size 0
        const auto correctOutput = std::vector<double>{2,3}; // truncation of f(t) at t<0
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        log.Record(areEqual(destination, correctOutput, THRESHOLD), "Kernel - WriteToBufferWithFractionalTimeShift() - 0 shift. empty destination buffer.");
    }
    {
        // integer delay, non-empty and padded (pre-allocated) destination
        
        lst::Kernel a{{1,2,3}, 1};
        const double shift = 3;
        auto destination = std::vector<double>{1,2,3,4,5,0,0,0,0,0}; // 10 elements
        const auto correctOutput = std::vector<double>{1,2,4,6,8,0,0,0,0,0};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        log.Record(areEqual(destination, correctOutput, THRESHOLD), "Kernel - WriteToBufferWithFractionalTimeShift() - integer delay, non-empty and padded (pre-allocated) destination");
    }
    {
        // fractional delay
        
        lst::Kernel a{{1,2,3,4,5}, 2};
        const double shift = 1.5;
        auto destination = std::vector<double>{};
        //left edge gets truncated
        const auto correctOutput = std::vector<double>{1.5,2.5,3.5,4.5,2.5};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        log.Record(areEqual(destination, correctOutput, THRESHOLD), "Kernel - WriteToBufferWithFractionalTimeShift() - fractional delay");
    }
    {
        // fractional delay, non-empty destination
        
        lst::Kernel a{{1,2,3,4,5}, 2};
        const double shift = 1.5;
        auto destination = std::vector<double>{1,2,3,4};
        //left edge gets truncated
        // 1.5,2.5,3.5,4.5,2.5 + 1,2,3,4
        const auto correctOutput = std::vector<double>{2.5,4.5,6.5,8.5,2.5};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        log.Record(areEqual(destination, correctOutput, THRESHOLD), "Kernel - WriteToBufferWithFractionalTimeShift() - 0.5 fractional delay, non-empty destination");
    }
    {
        // fractional delay (frac != 0.5)
        
        lst::Kernel a{{-2,3,-1}, 1};
        const double shift = 3.1; // 0.1 fractional part
        auto destination = std::vector<double>{};
        //left edge gets truncated
        const auto correctOutput = std::vector<double>{0,0,-1.8,2.5,-0.6,-0.1};
        a.WriteToBufferWithFractionalTimeShift(destination, shift);
        log.Record(areEqual(destination, correctOutput, THRESHOLD), "Kernel - WriteToBufferWithFractionalTimeShift() - fractional delay (!=0.5). empty destination. ");
    }
}

#endif
