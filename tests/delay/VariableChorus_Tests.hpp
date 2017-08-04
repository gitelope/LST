
#ifndef VariableChorus_Tests_hpp
#define VariableChorus_Tests_hpp

#include "VariableChorus.h"
#include "GraphManager.hpp"
#include "LookupTable.hpp"
#include "TabPlay.h"
#include "Constant.h"
#include <list>

void TestVariableChorus(TestLog & log)
{
    const double sampleRate = 48000;
    const size_t wavetableSize = 16384;
    {
        // pass-through

        Constant zero(0);
        Constant one(1);
        Constant & gain = one;
        Constant & baseDelay = zero;
        Constant & depth = zero;
        Constant & modulationRate = zero;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        
        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot
        
        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);
        
        VariableChorus chorus(wavetableSize); // pass in lowest frequency?
        chorus.SetInput(&tabPlay);
        chorus.ReserveMaximumDelayInSeconds(0);
        chorus.CreateNewTapWithWaveform(&gain, &baseDelay, &depth, &modulationRate, &sineTable);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, input, THRESHOLD), "VariableChorus - original signal");
    }
    {
        // constant single-sample delay
        Constant baseDelay(1./sampleRate);
        
        Constant zero(0);
        Constant one(1);
        Constant & gain = one;
        Constant & depth = zero;
        Constant & modulationRate = zero;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {0,8,6,7,5,3,0};
        
        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableChorus chorus(wavetableSize);
        chorus.SetInput(&tabPlay);
        chorus.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());
        
        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);

        chorus.CreateNewTapWithWaveform(&gain, &baseDelay, &depth, &modulationRate, &sineTable);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - constant single-sample delay");
    }
    {
        // constant fractional delay
        Constant baseDelay = 0.75/sampleRate;
    
        Constant zero(0);
        Constant one(1);
        Constant & gain = one;
        Constant & depth = zero;
        Constant & modulationRate = zero;
    
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
    
        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot
    
        VariableChorus chorus(wavetableSize);
        chorus.SetInput(&tabPlay);
        chorus.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());
    
        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);

        chorus.CreateNewTapWithWaveform(&gain, &baseDelay, &depth, &modulationRate, &sineTable);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - constant fractional delay");
    }
    {
        // offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant gain(1.);
        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const auto correctOutput = std::vector<double>
        {0,0,7,5,5,5,3,1};

        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot

        VariableChorus chorus(wavetableSize);
        chorus.SetInput(&tabPlay);
        chorus.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);

        chorus.CreateNewTapWithWaveform(&gain, &baseDelay, &depth, &modulationRate, &sineTable);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - offset sine delay");
        
    }
    {
        // fractional offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant gain(1.);
        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        
        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        
        const auto correctOutput = std::vector<double>
        {0,4,7,5.5, 5,4.5,3,1.5};
        
        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableChorus chorus(wavetableSize);
        chorus.SetInput(&tabPlay);
        chorus.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());
    
        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);

        chorus.CreateNewTapWithWaveform(&gain, &baseDelay, &depth, &modulationRate, &sineTable);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - fractional offset sine delay");
        
    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth

        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant gain(1.);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        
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
        LookupTable baseDelayTable(baseDelayValues);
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
        LookupTable depthTable(depthValues);
        TabPlay depth(&depthTable, false/*one-shot*/);
        
        // modulation (in samples = depth * unit sine)
        // 0, 0.2, 0, -0.1,  0, 0.3, 0, -0.5

        // input 8,7,6,5,4,3,2,1
        // delay (in samples = depth + modulation)
        // 0,0.3,0.2,0.2 0.4,0.8,0.6,0.2
        const double maxDelay = 0.8/sampleRate;
        const auto correctOutput = std::vector<double>
        {8,7.3,6.2,5.2, 4.4,3.8,2.6,1.2};
        
        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableChorus chorus(wavetableSize);
        chorus.SetInput(&tabPlay);
        chorus.ReserveMaximumDelayInSeconds(maxDelay);
    
        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);

        chorus.CreateNewTapWithWaveform(&gain, &baseDelay, &depth, &modulationRate, &sineTable);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - fractional offset sine delay. variable base delay and depth.");
        
    }
    {
        // multiple taps
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        LookupTable table(input);
        TabPlay tabPlay(&table,false); //one shot
        LookupTable sineTable(framesPerBuffer);
        GenerateWavetable(WaveShape::SINE,sineTable);
        
        VariableChorus chorus(wavetableSize);
        chorus.SetInput(&tabPlay);

        Constant gain(1.);
        
        std::list<Constant> baseDelays;
        std::list<Constant> depths;
        std::list<Constant> modulationRates;
        
        // dry tap, i.e. pass-through
        // out 8,7,6,5,4,3,2,1
        baseDelays.emplace_back(0);
        depths.emplace_back(0);
        modulationRates.emplace_back(0);
        chorus.CreateNewTapWithWaveform(&gain, &baseDelays.back(), &depths.back(), &modulationRates.back(), &sineTable);
        chorus.ReserveMaximumDelayInSeconds(baseDelays.back().value() + depths.back().value());

        // constant single-sample delay
        // out 0,8,7,6,5,4,3,2
        baseDelays.emplace_back(1./sampleRate);
        depths.emplace_back(0);
        modulationRates.emplace_back(0);
        chorus.CreateNewTapWithWaveform(&gain, &baseDelays.back(), &depths.back(), &modulationRates.back(), &sineTable);
        chorus.ReserveMaximumDelayInSeconds(baseDelays.back().value() + depths.back().value());

        // constant fractional delay
        // out 2.00, 7.75, 6.75, 5.75, 4.75, 3.75, 2.75, 1.75
        baseDelays.emplace_back(0.75/sampleRate);
        depths.emplace_back(0);
        modulationRates.emplace_back(0);
        chorus.CreateNewTapWithWaveform(&gain, &baseDelays.back(), &depths.back(), &modulationRates.back(), &sineTable);
        chorus.ReserveMaximumDelayInSeconds(baseDelays.back().value() + depths.back().value());

        // offset sine delay
        // (delay in samples = 1,2,1,0,1,2,1,0)
        // out 0 0 7 5 5 5 3 1
        baseDelays.emplace_back(1./sampleRate);
        depths.emplace_back(1./sampleRate);
        modulationRates.emplace_back(2.*sampleRate/framesPerBuffer);
        chorus.CreateNewTapWithWaveform(&gain, &baseDelays.back(), &depths.back(), &modulationRates.back(), &sineTable);
        chorus.ReserveMaximumDelayInSeconds(baseDelays.back().value() + depths.back().value());

        //     8,    7,    6,    5,    4,    3,    2,    1
        // +   0,    8,    7,    6,    5,    4,    3,    2
        // +   2, 7.75, 6.75, 5.75, 4.75, 3.75, 2.75, 1.75
        // +   0     0,    7,    5,    5,    5,    3,    1
        //    --------------------------------------------
        //    10,22.75,26.75,21.75,18.75,15.75,10.75, 5.75
        
        const auto correctOutput = std::vector<double>
        {10,22.75,26.75,21.75,18.75,15.75,10.75,5.75};

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - multiple taps");
    }
}

#endif
