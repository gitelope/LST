
#ifndef DelayTap_tests_hpp
#define DelayTap_tests_hpp

#include "DelayTap.hpp"
#include "MultiTapDelay.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestDelayTap()
{
    //arbitrary choice
    const double sampleRate = 48000;
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;
        const double tapLengthInSamples = delayTime * sampleRate;

        auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime);
        DelayTap delayTap(&mtd,delayTime);

        GraphManager graphManager(&delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
    }
    {
        // single-sample delay
        const double delayTime = 1./sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};
        
        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime);
        DelayTap delayTap(&mtd,delayTime);

        GraphManager graphManager(&delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
    {
        // fractional delay with linear interpolation
        const double delayTime = 0.5/sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        const size_t framesPerBuffer = input.size();
        auto output = std::vector<double>(framesPerBuffer);

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(delayTime);
        DelayTap delayTap(&mtd,delayTime);

        GraphManager graphManager(&delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif
