
#ifndef VariableDelayTap_Tests_hpp
#define VariableDelayTap_Tests_hpp

#include <delay/VariableDelayTap.hpp>
#include <delay/MultiTapDelay.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestVariableDelayTap (TestLog & log, const double threshold)
{
    //arbitrary
    const double sampleRate = 48000;
    {
        // constant 0 delay
        lst::Constant delayTime(0);

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        lst::VariableDelayTap tap(mtd,delayTime);
        lst::GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "VariableDelayTap - constant 0 delay");
    }
    {
        // constant single-sample delay
        lst::Constant delayTime(1./sampleRate);

        auto input = std::vector<double>
        {5,4,3,2,1};
        auto correctOutput = std::vector<double>
        {0,5,4,3,2};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        lst::VariableDelayTap tap(mtd,delayTime);
        lst::GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - constant single-sample delay");
    }
    {
        // constant fractional delay (with linear interpolation)
        lst::Constant delayTime(0.5/sampleRate);

        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {2.5,4.5,3.5,2.5,1.5};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        lst::VariableDelayTap tap(mtd,delayTime);
        lst::GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - consatnt fractional delay. linear interp.");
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

        lst::LookupTable delayTable(delayRamp, lst::InterpolationStrategy::linear);
        lst::TabPlay delayTime(delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,5,3,1};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        lst::VariableDelayTap tap(mtd,delayTime);
        lst::GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - ramping delay");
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
        
        lst::LookupTable delayTable(delayRamp,lst::InterpolationStrategy::linear);
        lst::TabPlay delayTime(delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,2.5,3.5,1.5};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        lst::VariableDelayTap tap(mtd,delayTime);
        lst::GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - ramping fractional delay. linear interp.");
    }
}

#endif
