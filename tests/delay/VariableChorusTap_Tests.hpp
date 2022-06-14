
#ifndef VariableChorusTap_Tests_hpp
#define VariableChorusTap_Tests_hpp

#include <delay/VariableChorusTap.hpp>
#include <delay/MultiTapDelay.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestVariableChorusTap (TestLog & log, const double threshold)
{
    const double sampleRate = 48000;
    {
        // pass-through

        lst::Constant zero(0);

        lst::Constant & baseDelay = zero;
        lst::Constant & depth = zero;
        lst::Constant & frequency = zero;

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot

        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);

        // base delay, depth, frequency, wavetable, multi-tap delay
        lst::VariableChorusTap vct(baseDelay, depth, frequency, sineTable, mtd);

        lst::GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "VariableChorusTap - original signal");
        
    }
    {
        // single-sample delay
        lst::Constant baseDelay(1./sampleRate);

        lst::Constant zero(0);
        lst::Constant & depth = zero;
        lst::Constant & frequency = zero;

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {0,8,6,7,5,3,0};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());
        
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);

        lst::VariableChorusTap vct(baseDelay,depth,frequency,sineTable,mtd);

        lst::GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "VariableChorusTap - single-sample delay");
        
    }
    {
        // fractional delay
        lst::Constant baseDelay = 0.75/sampleRate;

        lst::Constant zero(0);
        lst::Constant & depth = zero;
        lst::Constant & frequency = zero;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);

        lst::VariableChorusTap vct(baseDelay,depth,frequency,sineTable,mtd);

        lst::GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "VariableChorusTap - constant fractional delay");
        
    }
    {
        // offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        lst::Constant baseDelay(1./sampleRate);
        lst::Constant depth(1./sampleRate);
        lst::Constant frequency(2.*sampleRate/framesPerBuffer);
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const auto correctOutput = std::vector<double>
        {0,0,7,5,5,5,3,1};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot

        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);

        lst::VariableChorusTap vct(baseDelay,depth,frequency,sineTable,mtd);

        lst::GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "VariableChorusTap - offset sine delay");
        
    }
    {
        // fractional offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        lst::Constant baseDelay(1./sampleRate);
        lst::Constant depth(0.5/sampleRate);
        lst::Constant frequency(2.*sampleRate/framesPerBuffer);
        
        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5

        const auto correctOutput = std::vector<double>
        {0,4,7,5.5, 5,4.5,3,1.5};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot

        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);

        lst::VariableChorusTap vct(baseDelay,depth,frequency,sineTable,mtd);

        lst::GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "VariableChorusTap - fractional offset sine delay");
        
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
        lst::LookupTable baseDelayTable(baseDelayValues, lst::InterpolationStrategy::linear);
        lst::TabPlay baseDelay(baseDelayTable, false/*one-shot*/);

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
        lst::LookupTable depthTable(depthValues, lst::InterpolationStrategy::linear);
        lst::TabPlay depth(depthTable, false/*one-shot*/);

        // modulation (in samples = depth * unit sine)
        // 0, 0.2, 0, -0.1,  0, 0.3, 0, -0.5
        lst::Constant frequency(2.*sampleRate/framesPerBuffer);

        // input 8,7,6,5,4,3,2,1
        // delay (in samples = depth + modulation)
        // 0,0.3,0.2,0.2 0.4,0.8,0.6,0.2
        const double maxDelay = 0.8/sampleRate;
        const auto correctOutput = std::vector<double>
        {8,7.3,6.2,5.2, 4.4,3.8,2.6,1.2};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::MultiTapDelay mtd(tabPlay, lst::InterpolationStrategy::linear);
        mtd.ReserveMaximumDelayInSeconds(maxDelay);
        
        lst::LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);
        
        lst::VariableChorusTap vct(baseDelay,depth,frequency,sineTable,mtd);
        
        lst::GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "VariableChorusTap - fractional offset sine delay. variable base delay and depth.");
    }
}

#endif
