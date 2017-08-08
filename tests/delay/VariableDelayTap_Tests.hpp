
#ifndef VariableDelayTap_Tests_hpp
#define VariableDelayTap_Tests_hpp

#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include "LookupTable.hpp"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestVariableDelayTap(TestLog & log)
{
    //arbitrary
    const double sampleRate = 48000;
    {
        // constant 0 delay
        Constant delayTime(0);

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(&tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, THRESHOLD), "VariableDelayTap - constant 0 delay");
    }
    {
        // constant single-sample delay
        Constant delayTime(1./sampleRate);

        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};
        const size_t framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(&tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"VariableDelayTap - constant single-sample delay");
    }
    {
        // constant fractional delay (with linear interpolation)
        Constant delayTime(0.5/sampleRate);

        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(&tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"VariableDelayTap - consatnt fractional delay. linear interp.");
    }
    {
        // ramping delay
        auto delayRamp = std::vector<double>
        {
            4./sampleRate,
            3./sampleRate,
            2./sampleRate,
            1./sampleRate,
            0./sampleRate
        };
        const double maxDelay = *std::max_element(begin(delayRamp),end(delayRamp));

        LookupTable delayTable(delayRamp, InterpolationStrategy::linear);
        TabPlay delayTime(&delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(&tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"VariableDelayTap - ramping delay");
    }
    {
        // ramping fractional delay (with linear interpolation)
        auto delayRamp = std::vector<double>
        {
            4.5/sampleRate,
            3.5/sampleRate,
            2.5/sampleRate,
            1.5/sampleRate,
            0.5/sampleRate
        };
        const double maxDelay = *std::max_element(begin(delayRamp),end(delayRamp));
        
        LookupTable delayTable(delayRamp,InterpolationStrategy::linear);
        TabPlay delayTime(&delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,2.5,3.5,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(&tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD),"VariableDelayTap - ramping fractional delay. linear interp.");
    }
}

#endif
