
#ifndef MultichannelTests_hpp
#define MultichannelTests_hpp

#include "MonoToStereo_Tests.hpp"
#include "SampleInterleaver_Tests.hpp"

void TestMultichannel()
{
    TestMonoToStereo();
    TestSampleInterleaver();
    
    cout << "passed - multichannel" << endl;
}

#endif
