
#ifndef MultichannelTests_hpp
#define MultichannelTests_hpp

#include "MonoToStereo_Tests.hpp"
#include "SampleInterleaver_Tests.hpp"

void TestMultichannel(TestLog & log)
{
    TestMonoToStereo(log);
    TestSampleInterleaver(log);
    
    cout << "passed - multichannel" << endl;
}

#endif
