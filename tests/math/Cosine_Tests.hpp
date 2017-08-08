
#ifndef Cosine_Tests_hpp
#define Cosine_Tests_hpp

#include "Cosine.hpp"
#include "LookupTable.hpp"
#include "GraphManager.hpp"

void TestCosine(TestLog & log)
{
    const auto input = std::vector<double>
    {
        0.,
        M_PI / 3.,
        M_PI / 2.,
        2.*M_PI / 3.,
        M_PI,
        4.*M_PI / 3.,
        3.*M_PI / 2.,
        5.*M_PI / 3.
    };
    const auto correctOutput = std::vector<double>
    {
        1.,
        0.5,
        0,
        -0.5,
        -1.,
        -0.5,
        0.,
        0.5
    };
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = 8;
    
    LookupTable table(input, InterpolationStrategy::linear);
    TabPlay wavetablePlayer(&table,false);
    Cosine cosine(&wavetablePlayer);
    
    GraphManager graphManager(&cosine);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    
    log.Record(areEqual(graphManager.out(), correctOutput, THRESHOLD),"Cosine");
}

#endif
