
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

        const double inputArray[] = {-1.054, 3.11, -4.8, 2.6}; const int size = 4;

        ArrayWrapper aw;
        const double samplingRate = 48000;
        const int framesPerBuffer = size;
        aw.PrepareToPlay (samplingRate, framesPerBuffer);
        aw.LoadArray (inputArray, size);

        log.Record (areEqual (aw.out(), lst::Buffer (inputArray, size), threshold), "ArrayWrapper - full block");
    }
    {
        const double inputArray1[] = {1,2,3}; const int partialBlockSize = 3;
        const double inputArray2[] = {4,5,6,7,8,9,10,11}; const int blockSize = 8;

        ArrayWrapper aw;
        GraphManager graphManager {aw};

        graphManager.PrepareToPlay (0, blockSize);

        // partial block
        aw.LoadArray (inputArray1, partialBlockSize);
        const lst::Buffer out1 = graphManager.out (1, partialBlockSize);

        // full block
        aw.LoadArray (inputArray2, blockSize);
        const lst::Buffer out2 = graphManager.out();

        log.Record (areEqual (out1,
                              lst::Buffer (inputArray1, partialBlockSize),
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (out2,
                              lst::Buffer (inputArray2, blockSize),
                              threshold)
                    ,
                   "ArrayWrapper - partial block, full block");
    }
}

#endif
