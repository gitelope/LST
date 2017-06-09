
#ifndef ChorusTap_Tests_hpp
#define ChorusTap_Tests_hpp

#include "ChorusTap.h"
#include "MultiTapDelay.h"
#include "SampleTable.h"
#include "WritableTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"
#include "WaveformGenerator.h"

void TestChorusTap()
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot

        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);

        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,&sineTable,&mtd);

        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        
        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,&sineTable,&mtd);
        
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        
        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,&sineTable,&mtd);
        
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        
        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,&sineTable,&mtd);
        
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay+depth);
        
        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        ChorusTap ct(baseDelay,depth,frequency,&sineTable,&mtd);
        
        GraphManager graphManager(&ct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
    }
}

#endif
