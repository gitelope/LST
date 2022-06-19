
#ifndef Constant_Tests_hpp
#define Constant_Tests_hpp

#include <math/Constant.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

//Since Constant is always a leaf node (no input) only output,
//there is no need to test feedback. Also, no streaming (variable)
//input parameters.

void TestConstant (TestLog & log, const double threshold)
{
    {
        const double a = 42;

        const size_t framesPerBuffer = 128;
        auto correctResult = std::vector<double>(framesPerBuffer,a);

        lst::Constant constant(a);

        lst::GraphManager graphManager(constant);
        graphManager.PrepareToPlay(0, framesPerBuffer);

        const auto output = graphManager.out();

        log.Record(areEqual(output, correctResult, threshold),"Constant - full block requested");
    }
    {
        const double c = 42;
        const size_t framesPerBuffer = 6;
        const size_t samplesRequested = 4;

        lst::Constant constant (c);

        lst::GraphManager graphManager (constant);
        graphManager.PrepareToPlay (0, framesPerBuffer);

        // partial block
        bool result1 = true;
        {
            const auto output = graphManager.out (1, samplesRequested);
            for (size_t i = 0; i < samplesRequested; ++i)
            {
                if (output[i] != c) result1 = false;
            }
        }
        // full block
        const bool result2 = areEqual (graphManager.out (),
                                       std::vector<double> (framesPerBuffer, c),
                                       threshold);

        log.Record (result1 && result2, "Constant - partial block, full block");
    }
}

#endif
