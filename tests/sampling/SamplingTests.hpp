
#ifndef SamplingTests_hpp
#define SamplingTests_hpp

#include "WritableTable_Tests.hpp"
#include "SampleTable_Tests.hpp"
#include "TabPlay_Tests.hpp"
#include "TabPlayExperimental_Tests.hpp"
#include "LookupOscillator_Tests.hpp"
#include "LookupOscillator2_Tests.hpp"
#include "VariableLookupOscillator_Tests.hpp"

void TestSampling()
{
    TestSampleTable();
    TestWritableTable();
    TestTabPlay();
    TestTabPlayExperimental();
    TestLookupOscillator();
    TestLookupOscillator2();
    TestVariableLookupOscillator();
    cout << "passed - sampling" << endl;
}

#endif
