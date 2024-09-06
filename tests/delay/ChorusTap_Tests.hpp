
#ifndef ChorusTap_Tests_hpp
#define ChorusTap_Tests_hpp

#include <delay/ChorusTap.hpp>
#include <delay/MultiTapDelay.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestChorusTap (TestLog & log, const double threshold)
{
    const double sampleRate = 48000;
    {
        // pass-through
        const double baseDelay = 0;
        const double depth = 0;
        const double frequency = 0;

        const lst::Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);
        lst::ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        lst::GraphManager graphManager(ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "ChorusTap - original signal");
    }
    {
        // single-sample delay
        const double baseDelay = 1./sampleRate;
        const double depth = 0;
        const double frequency = 0;

        const lst::Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {0,8,6,7,5,3,0};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);
        lst::ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        lst::GraphManager graphManager(ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "ChorusTap - single-sample delay");
    }
    {
        // fractional delay
        const double baseDelay = 0.75/sampleRate;
        const double depth = 0;
        const double frequency = 0;

        const lst::Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);
        lst::ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        lst::GraphManager graphManager(ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "ChorusTap - fractional delay");
    }
    {
        // offset sine delay
        const lst::Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const lst::Buffer correctOutput {0,0,7,5,5,5,3,1};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot

        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);
        lst::ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        lst::GraphManager graphManager(ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "ChorusTap - offset sine delay");
    }
    {
        // fractional offset sine delay
        const lst::Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5

        const lst::Buffer correctOutput {0,4,7,5.5, 5,4.5,3,1.5};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);
        lst::ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        lst::GraphManager graphManager(ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "ChorusTap - fractional offset sine delay");
    }
}

#endif
