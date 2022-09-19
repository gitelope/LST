
#ifndef ArrayWrapper_Tests_hpp
#define ArrayWrapper_Tests_hpp

#include <misc/ArrayWrapper.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestArrayWrapper (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        // would be better to use random doubles.
        // also, could test for exact equality.

        const double input[] = {-1.054,3.11,-4.8,2.6};
        const size_t inputLength = 4;
        const std::vector<double> inputVector (input,input+inputLength);

        ArrayWrapper aw;
        const double samplingRate = 48000;
        const size_t framesPerBuffer = 4;
        aw.PrepareToPlay (samplingRate, framesPerBuffer);
        aw.LoadArray (input, framesPerBuffer);

        auto output = aw.out();

        log.Record(areEqual(output,inputVector,threshold), "ArrayWrapper - full block");
    }
    {
        const double input1[] = {1,2,3};
        const size_t inputLength1 = 3;
        const std::vector<double> inputVector1 (input1, input1 + inputLength1);

        const double input2[] = {4,5,6,7,8,9,10,11};
        const size_t inputLength2 = 8;
        const std::vector<double> inputVector2 (input2, input2 + inputLength2);

        const size_t partialBlockSize = inputLength1;
        assert (inputVector1.size() == partialBlockSize);

        const size_t blockSize = inputLength2;
        assert (inputVector2.size() == blockSize);

        ArrayWrapper aw;
        GraphManager graphManager {aw};

        graphManager.PrepareToPlay (0, blockSize);

        // partial block
        aw.LoadArray (input1, inputLength1);
        const auto out1 = graphManager.out (1, partialBlockSize);

        // full block
        aw.LoadArray (input2, inputLength2);
        const auto out2 = graphManager.out ();

        log.Record (areEqual (out1,
                              inputVector1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (out2,
                              inputVector2,
                              threshold)
                    ,
                   "ArrayWrapper - partial block, full block");
    }
}

#endif
