
#ifndef MultichannelTests_hpp
#define MultichannelTests_hpp

#include "BufferConcatenator_Tests.hpp"
#include "MonoToStereo_Tests.hpp"
#include "SampleInterleaver_Tests.hpp"

void TestMultichannel (TestLog & log)
{
    TestMonoToStereo (log, 0);
    TestSampleInterleaver (log, 0);
    TestBufferConcatenator (log, 0);
}

#endif
