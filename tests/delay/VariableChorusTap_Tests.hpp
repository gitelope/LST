
#ifndef VariableChorusTap_Tests_hpp
#define VariableChorusTap_Tests_hpp

#include "VariableChorusTap.h"
#include "MultiTapDelay.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestVariableChorusTap()
{
    const double sampleRate = 48000;
    {
        // pass-through

        Constant zero(0);

        Constant & baseDelay = zero;
        Constant & depth = zero;
        Constant & frequency = zero;

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot

        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

        // base delay, depth, frequency, wavetable, multi-tap delay
        VariableChorusTap vct(&baseDelay, &depth, &frequency, &sineTable, &mtd);

        GraphManager graphManager(&vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
        
    }
    {
        // single-sample delay
        Constant baseDelay(1./sampleRate);

        Constant zero(0);
        Constant & depth = zero;
        Constant & frequency = zero;

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {0,8,6,7,5,3,0};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());
        
        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

        VariableChorusTap vct(&baseDelay,&depth,&frequency,&sineTable,&mtd);

        GraphManager graphManager(&vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
    }
    {
        // fractional delay
        Constant baseDelay = 0.75/sampleRate;

        Constant zero(0);
        Constant & depth = zero;
        Constant & frequency = zero;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

        VariableChorusTap vct(&baseDelay,&depth,&frequency,&sineTable,&mtd);

        GraphManager graphManager(&vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
    }
    {
        // offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant frequency(2.*sampleRate/framesPerBuffer);
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const auto correctOutput = std::vector<double>
        {0,0,7,5,5,5,3,1};

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot

        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

        VariableChorusTap vct(&baseDelay,&depth,&frequency,&sineTable,&mtd);

        GraphManager graphManager(&vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
    }
    {
        // fractional offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant frequency(2.*sampleRate/framesPerBuffer);
        
        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5

        const auto correctOutput = std::vector<double>
        {0,4,7,5.5, 5,4.5,3,1.5};

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot

        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

        VariableChorusTap vct(&baseDelay,&depth,&frequency,&sineTable,&mtd);

        GraphManager graphManager(&vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth

        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        const auto baseDelayValues = std::vector<double>
        {
            0.0/sampleRate,
            0.1/sampleRate,
            0.2/sampleRate,
            0.3/sampleRate,
            0.4/sampleRate,
            0.5/sampleRate,
            0.6/sampleRate,
            0.7/sampleRate
        };
        SampleTable baseDelayTable(baseDelayValues,sampleRate);
        TabPlay baseDelay(&baseDelayTable, false/*one-shot*/);

        // all the depth values at the zero-crossings
        // don't have any effect on the results since
        // depth * 0 = 0
        const auto depthValues = std::vector<double>
        {
            9.63/sampleRate, // zero-crossing
            0.2 /sampleRate,
            7.25/sampleRate, // zero-crossing
            0.1 /sampleRate,
            3.11/sampleRate, // zero-crossing
            0.3 /sampleRate,
            4.23/sampleRate, // zero-crossing
            0.5 /sampleRate
        };
        SampleTable depthTable(depthValues,sampleRate);
        TabPlay depth(&depthTable, false/*one-shot*/);

        // modulation (in samples = depth * unit sine)
        // 0, 0.2, 0, -0.1,  0, 0.3, 0, -0.5
        Constant frequency(2.*sampleRate/framesPerBuffer);

        // input 8,7,6,5,4,3,2,1
        // delay (in samples = depth + modulation)
        // 0,0.3,0.2,0.2 0.4,0.8,0.6,0.2
        const double maxDelay = 0.8/sampleRate;
        const auto correctOutput = std::vector<double>
        {8,7.3,6.2,5.2, 4.4,3.8,2.6,1.2};
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        MultiTapDelay mtd;
        mtd.RegisterSource(&tabPlay);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        
        WritableTable sineTable(framesPerBuffer);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        
        VariableChorusTap vct(&baseDelay,&depth,&frequency,&sineTable,&mtd);
        
        GraphManager graphManager(&vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
    }
}

#endif
