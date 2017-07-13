
#ifndef SampleInterleaver_Tests_hpp
#define SampleInterleaver_Tests_hpp

#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "SampleInterleaver.h"
#include "GraphManager.hpp"

void TestSampleInterleaver()
{
    auto a = std::vector<double>{1,3,5,7};
    auto b = std::vector<double>{2,4,6,8};
    const auto correctOutput = std::vector<double>{1,2,3,4,5,6,7,8};

    const double sampleRate = 1; //arbitrary
    const size_t framesPerBuffer = a.size();

    LookupTableNew table1(a);
    LookupTableNew table2(b);

    TabPlay tabPlay1(&table1,false);
    TabPlay tabPlay2(&table2,false);

    const double gain = 1.;
    SampleInterleaver sampleInterleaver(gain);
    sampleInterleaver.AddInput(&tabPlay1);
    sampleInterleaver.AddInput(&tabPlay2);

    GraphManager graphManager(&sampleInterleaver);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    const auto output = graphManager.out();

    assert(areEqual(output, correctOutput, THRESHOLD));
}

#endif
