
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
        Constant dryGain(1);
        Constant masterGain(1);

        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, THRESHOLD), "VariableChorus - original signal");
    }
    {
        // constant single-sample delay
        Constant baseDelay(1./sampleRate);
        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant depth(0);
        Constant modulationRate(0);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();
        
        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,8,6,7,5,3,0};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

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
        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant depth(0);
        Constant modulationRate(0);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
    
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
    
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - constant fractional delay");
    }
    {
        // offset sine delay
        const std::vector<double> input
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const std::vector<double> correctOutput
        {0,0,7,5,5,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);
        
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

        Constant dryGain(0);
        Constant masterGain(1);
        Constant wetGain(1);
        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        
        const auto correctOutput = std::vector<double>
        {0,4,7,5.5, 5,4.5,3,1.5};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - fractional offset sine delay");
        
    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth

        const std::vector<double> input
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        const double maxRate = modulationRate.value();
        
        const std::vector<double> baseDelayValues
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
        const double maxBaseDelay = * std::max_element(std::begin(baseDelayValues), std::end(baseDelayValues));
        LookupTable baseDelayTable(baseDelayValues, InterpolationStrategy::linear);
        TabPlay baseDelay(&baseDelayTable, false/*one-shot*/);
        
        // all the depth values at the zero-crossings
        // don't have any effect on the results since
        // depth * 0 = 0
        const std::vector<double> depthValues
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
        const std::vector<double> instantDepth // the value added to base delay
        {
            0, // zero-crossing
            0.2 /sampleRate,
            0, // zero-crossing
            0.1 /sampleRate,
            0, // zero-crossing
            0.3 /sampleRate,
            0, // zero-crossing
            0.5 /sampleRate
        };
        const double maxDepth = * std::max_element(std::begin(instantDepth), std::end(instantDepth));
        LookupTable depthTable(depthValues, InterpolationStrategy::linear);
        TabPlay depth(&depthTable, false/*one-shot*/);
        
        // modulation (in samples = depth * unit sine)
        // 0, 0.2, 0, -0.1,  0, 0.3, 0, -0.5

        // input 8,7,6,5,4,3,2,1
        // delay (in samples = depth + modulation)
        // 0,0.3,0.2,0.2 0.4,0.8,0.6,0.2
        const std::vector<double> correctOutput
        {8,7.3,6.2,5.2, 4.4,3.8,2.6,1.2};
        
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - fractional offset sine delay. variable base delay and depth.");
        
    }
    {
        // multiple taps
        const std::vector<double> input
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        Constant dryGain(1);
        Constant masterGain(1);
        Constant wetGain(1.);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(&table,false); //one shot

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear);
        chorus.SetAntiAliasing(false);

        std::list<Constant> baseDelays;
        std::list<Constant> depths;
        std::list<Constant> modulationRates;

        {
            // constant single-sample delay
            // out 0,8,7,6,5,4,3,2
            baseDelays.emplace_back(1./sampleRate);
            depths.emplace_back(0);
            modulationRates.emplace_back(0);
            const double maxBaseDelay = baseDelays.back().value();
            const double maxDepth = depths.back().value();
            const double maxFrequency = modulationRates.back().value();
            chorus.CreateNewTapWithWaveform(wetGain, baseDelays.back(), depths.back(), modulationRates.back(), sineTable, maxBaseDelay, maxDepth, maxFrequency);
        }

        {
            // constant fractional delay
            // out 2.00, 7.75, 6.75, 5.75, 4.75, 3.75, 2.75, 1.75
            baseDelays.emplace_back(0.75/sampleRate);
            depths.emplace_back(0);
            modulationRates.emplace_back(0);
            const double maxBaseDelay = baseDelays.back().value();
            const double maxDepth = depths.back().value();
            const double maxFrequency = modulationRates.back().value();
            chorus.CreateNewTapWithWaveform(wetGain, baseDelays.back(), depths.back(), modulationRates.back(), sineTable, maxBaseDelay, maxDepth, maxFrequency);
        }

        {
            // offset sine delay
            // (delay in samples = 1,2,1,0,1,2,1,0)
            // out 0 0 7 5 5 5 3 1
            baseDelays.emplace_back(1./sampleRate);
            depths.emplace_back(1./sampleRate);
            modulationRates.emplace_back(2.*sampleRate/framesPerBuffer);
            const double maxBaseDelay = baseDelays.back().value();
            const double maxDepth = depths.back().value();
            const double maxFrequency = modulationRates.back().value();
            chorus.CreateNewTapWithWaveform(wetGain, baseDelays.back(), depths.back(), modulationRates.back(), sineTable, maxBaseDelay, maxDepth, maxFrequency);
        }

        //     8,    7,    6,    5,    4,    3,    2,    1
        // +   0,    8,    7,    6,    5,    4,    3,    2
        // +   2, 7.75, 6.75, 5.75, 4.75, 3.75, 2.75, 1.75
        // +   0     0,    7,    5,    5,    5,    3,    1
        //    --------------------------------------------
        //    10,22.75,26.75,21.75,18.75,15.75,10.75, 5.75
        
        const std::vector<double> correctOutput
        {10,22.75,26.75,21.75,18.75,15.75,10.75,5.75};

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableChorus - multiple taps");
    }
}

#endif
