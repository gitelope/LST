
#ifndef SamplingTests_hpp
#define SamplingTests_hpp

#include "WritableTable_Tests.hpp"
#include "SampleTable_Tests.hpp"
#include "TabPlay_Tests.hpp"

void TestSampling()
{
    TestSampleTable();
    TestWritableTable();
    TestTabPlay();
    cout << "passed - sampling" << endl;
}

#endif
