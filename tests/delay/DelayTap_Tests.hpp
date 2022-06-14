
#ifndef DelayTap_Tests_hpp
#define DelayTap_Tests_hpp

#include <delay/DelayTap.hpp>
#include <delay/MultiTapDelay.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestDelayTap (TestLog & log, const double threshold)
{
    //arbitrary choice
    const double sampleRate = 48000;
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;

        auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);
        lst::DelayTap delayTap(mtd,delayTime);
        lst::GraphManager graphManager(delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold),"DelayTap - original signal");
    }
    {
        // single-sample delay
        const double delayTime = 1./sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};

        const size_t framesPerBuffer = input.size();
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);
        lst::DelayTap delayTap(mtd,delayTime);
        lst::GraphManager graphManager(delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"DelayTap - 1-sample delay");
    }
    {
        // fractional delay with linear interpolation
        const double delayTime = 0.5/sampleRate;
        auto input = std::vector<double>
        {5,4,3,2,1};

        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime);
        lst::DelayTap delayTap(mtd,delayTime);

        lst::GraphManager graphManager(delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"DelayTap - fractional delay. linear interp.");
    }
}

#endif
