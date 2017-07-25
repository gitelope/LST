
#ifndef SamplingTests_hpp
#define SamplingTests_hpp

#include "LookupTable_Tests.hpp"
#include "TabPlay_Tests.hpp"
#include "TabPlayExperimental_Tests.hpp"
#include "LookupOscillator_Tests.hpp"
#include "LookupOscillator2_Tests.hpp"
#include "VariableLookupOscillator_Tests.hpp"

void TestSampling(TestLog & log)
{
    TestLookupTable(log);
    TestTabPlay();
    TestTabPlayExperimental();
    TestLookupOscillator();
    TestLookupOscillator2();
    TestVariableLookupOscillator();
    cout << "passed - sampling" << endl;
}

#endif
