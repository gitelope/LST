
#ifndef SampleInterleaver_Tests_hpp
#define SampleInterleaver_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <multichannel/SampleInterleaver.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestSampleInterleaver (TestLog & log, const double threshold)
{
    auto a = std::vector<double>{1,3,5,7};
    auto b = std::vector<double>{2,4,6,8};
    const auto correctOutput = std::vector<double>{1,2,3,4,5,6,7,8};

    const double sampleRate = 1; //arbitrary
    const size_t framesPerBuffer = a.size();

    lst::LookupTable table1(a, lst::InterpolationStrategy::linear);
    lst::LookupTable table2(b, lst::InterpolationStrategy::linear);

    lst::TabPlay tabPlay1(table1,false);
    lst::TabPlay tabPlay2(table2,false);

    const double gain = 1.;
    lst::SampleInterleaver sampleInterleaver(gain);
    sampleInterleaver.AddInput(tabPlay1);
    sampleInterleaver.AddInput(tabPlay2);

    lst::GraphManager graphManager(sampleInterleaver);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();

    log.Record(areEqual(output, correctOutput, threshold),"SampleInterleaver");
}

#endif
