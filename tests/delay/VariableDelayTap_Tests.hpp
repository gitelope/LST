
#ifndef VariableDelayTap_Tests_hpp
#define VariableDelayTap_Tests_hpp

#include <delay/VariableDelayTap.hpp>
#include <delay/MultiTapDelay.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <cassert>

void TestVariableDelayTap (TestLog & log, const double threshold)
{
    using namespace lst;
    //arbitrary
    const double sampleRate = 48000;
    {
        // constant 0 delay
        Constant delayTime(0);

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "VariableDelayTap - constant 0 delay");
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
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - constant single-sample delay");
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
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - constant fractional delay. linear interp.");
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
        TabPlay delayTime(delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(tap);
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
        
        LookupTable delayTable(delayRamp,InterpolationStrategy::linear);
        TabPlay delayTime(delayTable,false/*one-shot*/);
        auto input = std::vector<double>
        {5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        // note: assumes linear interpolation is used.
        auto correctOutput = std::vector<double>
        {0,0,2.5,3.5,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        VariableDelayTap tap(mtd,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"VariableDelayTap - ramping fractional delay. linear interp.");
    }
    {
        // constant single-sample delay
        Constant delayTime (1./sampleRate);

        std::vector<double> input          {11,10,9,8,7,6,5,4,3,2,1};
        std::vector<double> correctOutput1 {0,11,10};
        std::vector<double> correctOutput2 {9,8,7,6,5,4,3,2};

        const auto partialBlockSize = correctOutput1.size();
        const auto blockSize = correctOutput2.size();
        assert (input.size() == partialBlockSize + blockSize);

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay tabPlay (table,false); //one shot
        MultiTapDelay mtd (tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds (delayTime.value());
        VariableDelayTap vdt (mtd, delayTime);
        GraphManager graphManager (vdt);
        graphManager.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput2,
                              threshold),
                    "VariableDelayTap - partial buffer, full buffer. constant delay.");
    }
    {
        // time-varying delay
        const auto T = 1./sampleRate;
        const std::vector<double> delays {0,0,0, T,T,T,T, 2*T,2*T,2*T,2*T};
        const LookupTable d
        {
            delays,
            InterpolationStrategy::linear

        };
        TabPlay delay {d, false};

        std::vector<double> input          {11,10,9, 8,7,6,5, 4,3,2,1};
        std::vector<double> correctOutput1 {11,10,9};
        std::vector<double> correctOutput2 {9,8,7,6, 6,5,4,3};

        const auto partialBlockSize = correctOutput1.size();
        const auto blockSize = correctOutput2.size();
        assert (input.size() == partialBlockSize + blockSize);

        LookupTable t (input, InterpolationStrategy::linear);
        TabPlay tabPlay (t, false); //one shot
        MultiTapDelay mtd (tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds (*std::max_element (delays.begin(), delays.end()));
        VariableDelayTap vdt (mtd, delay);
        GraphManager graphManager (vdt);
        graphManager.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput2,
                              threshold),
                    "VariableDelayTap - partial buffer, full buffer. variable delay.");
    }
}

#endif
