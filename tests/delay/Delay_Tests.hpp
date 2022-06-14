
#ifndef Delay_Tests_hpp
#define Delay_Tests_hpp

#include <delay/Delay.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestDelay (TestLog & log, const double threshold)
{
    const double sampleRate = 1; // arbitrary choice
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;
        auto input = std::vector<double>
        {1,0,0,0};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Delay delay(delayTime,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, input.size());

        auto const output = graphManager.out();
        log.Record(areEqual(output, input, threshold),"Delay - zero delay");
    }
    {
        //delay input impulse by a sample
        const double delayTime = 1./sampleRate;

        auto input = std::vector<double>
        {1,0,0,0};
        const auto correctOutput = std::vector<double>
        {0,1,0,0};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Delay delay(delayTime,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        auto const output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"Delay - 1-sample delay");
    }
    {
        // delay input impulse by fractional amount.
        // assumes linear interpolation is used.
        const double delayTime = 0.5/sampleRate;

        auto input = std::vector<double>
        {1,0,0,0};
        const auto correctOutput = std::vector<double>
        {0.5,0.5,0,0};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Delay delay(delayTime,tabPlay, lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());
        auto const output = graphManager.out();

        log.Record(areEqual(output, correctOutput, threshold),"Delay - fractional sample delay. linear interpolation.");
    }
}

#endif
