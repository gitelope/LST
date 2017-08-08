
#ifndef ChorusTap_Tests_hpp
#define ChorusTap_Tests_hpp

#include "ChorusTap.h"
#include "MultiTapDelay.h"
#include "LookupTable.hpp"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestChorusTap(TestLog & log)
{
    const double sampleRate = 48000;
    {
        // pass-through
        const double baseDelay = 0;
        const double depth = 0;
        const double frequency = 0;

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, THRESHOLD), "ChorusTap - original signal");
    }
    {
        // single-sample delay
        const double baseDelay = 1./sampleRate;
        const double depth = 0;
        const double frequency = 0;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {0,8,6,7,5,3,0};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "ChorusTap - single-sample delay");
    }
    {
        // fractional delay
        const double baseDelay = 0.75/sampleRate;
        const double depth = 0;
        const double frequency = 0;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "ChorusTap - fractional delay");
    }
    {
        // offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const auto correctOutput = std::vector<double>
        {0,0,7,5,5,5,3,1};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "ChorusTap - offset sine delay");
    }
    {
        // fractional offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        
        const auto correctOutput = std::vector<double>
        {0,4,7,5.5, 5,4.5,3,1.5};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        MultiTapDelay mtd(tabPlay, InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,sineTable,mtd);
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "ChorusTap - fractional offset sine delay");
    }
}

#endif
