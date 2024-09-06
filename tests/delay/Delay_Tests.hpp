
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
        const lst::Buffer input {1,0,0,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Delay delay(delayTime,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, input.size());

        log.Record(areEqual(graphManager.out(), input, threshold),"Delay - zero delay");
    }
    {
        //delay input impulse by a sample
        const double delayTime = 1./sampleRate;

        const lst::Buffer input {1,0,0,0};
        const lst::Buffer correctOutput {0,1,0,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Delay delay(delayTime,tabPlay,lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Delay - 1-sample delay");
    }
    {
        // delay input impulse by fractional amount.
        // assumes linear interpolation is used.
        const double delayTime = 0.5/sampleRate;

        const lst::Buffer input {1,0,0,0};
        const lst::Buffer correctOutput {0.5,0.5,0,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Delay delay(delayTime,tabPlay, lst::InterpolationStrategy::linear);
        lst::GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Delay - fractional sample delay. linear interpolation.");
    }
}

#endif
