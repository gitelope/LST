
#ifndef QuadChorusTests_hpp
#define QuadChorusTests_hpp

#include <delay/QuadChorus.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestQuadChorus (TestLog & log, const double threshold)
{
    const size_t wavetableSize = 16384;
    const double sampleRate = 48000;
    {
        // pass-through, all wet
        const double gain = 1.;
        const double baseDelay = 0;
        const double depth = 0;
        const double frequency = 0;
        const double wetDryMix = 1.;

        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot

        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);

        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "QuadChorus - original signal (mix all wet)");
    }
    {
        // pass-through, all dry
        const double gain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 0;
        const double wetDryMix = 0;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);
        
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "QuadChorus - original signal (mix all dry)");
    }
    {
        // single-sample delay
        const double gain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0;
        const double frequency = 0;
        const double wetDryMix = 1.;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {0,8,6,7,5,3,0};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);
        
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "QuadChorus - single-sample delay");
        
    }
    {
        // fractional delay
        const double gain  = 1.;
        const double baseDelay = 0.75/sampleRate;
        const double depth = 0;
        const double frequency = 0;
        const double wetDryMix = 1.;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);
        
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "QuadChorus - fractional delay");
        
    }
    {
        // offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        const double wetDryMix = 1.;

        // delay (in samples)
        // 1,2,1,0,1,2,1,0
        // 1,0,1,2,1,0,1,2
        // 2,1,0,1,2,1,0,1
        // 0,1,2,1,0,1,2,1

        // 0, 0, 7, 5, 5, 5, 3, 1
        // 0, 7, 7, 7, 5, 3, 3, 3
        // 0, 8, 6, 6, 6, 4, 2, 2
        // 8, 8, 8, 6, 4, 4, 4, 2
        //-----------------------
        // 8,23,28,24,20,16,12, 8
        
        // /4
        // 2,5.75,7,6,5,4,3,2
        
        const auto correctOutput = std::vector<double>
        {2,5.75,7,6,5,4,3,2};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);
        
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "QuadChorus - offset sine delay");
        
    }
    {
        // fractional offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 4.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        const double wetDryMix = 1.;
        
        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 1.0,0.5,1.0,1.5, 1.0,0.5,1.0,1.5
        // 1.5,1.0,0.5,1.0, 1.5,1.0,0.5,1.0
        // 0.5,1.0,1.5,1.0, 0.5,1.0,1.5,1.0

        //   0,   4,   7, 5.5,   5, 4.5,   3, 1.5
        //   0, 7.5,   7, 6.5,   5, 3.5,   3, 2.5
        //   0,   8, 6.5,   6, 5.5,   4, 2.5,   2
        //   4,   8, 7.5,   6, 4.5,   4, 3.5,   2
        //---------------------------------------
        //   4,27.5, 28,   24,  20,  16,  12,   8
        const auto correctOutput = std::vector<double>
        {4,27.5,28,24,20,16,12,8};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot

        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);
        
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "QuadChorus - fractional offset sine delay");
        
    }
    {
        // fractional offset sine delay
        // plus dry signal
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        const double gain = 8.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        const double wetDryMix = 0.5;
        
        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 1.0,0.5,1.0,1.5, 1.0,0.5,1.0,1.5
        // 1.5,1.0,0.5,1.0, 1.5,1.0,0.5,1.0
        // 0.5,1.0,1.5,1.0, 0.5,1.0,1.5,1.0
        
        //   0,   4,   7, 5.5,   5, 4.5,   3, 1.5
        //   0, 7.5,   7, 6.5,   5, 3.5,   3, 2.5
        //   0,   8, 6.5,   6, 5.5,   4, 2.5,   2
        //   4,   8, 7.5,   6, 4.5,   4, 3.5,   2
        //---------------------------------------
        //   4,27.5,  28,  24,  20,  16,  12,   8

        //+ 32,  28,  24,  20,  16,  12,   8,   4
        //---------------------------------------
        //  36,55.5,  52,  44,  36,  28,  20,  12
        const auto correctOutput = std::vector<double>
        {36,55.5,52,44,  36,28,20,12};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::QuadChorus chorus(tabPlay, gain, baseDelay, depth, frequency, wetDryMix, wavetableSize, lst::InterpolationStrategy::linear);
        
        //LookupTable sineTable(framesPerBuffer, lst::InterpolationStrategy::linear);
        //GenerateWavetable(WaveShape::SINE,sineTable);
        
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "QuadChorus - fractional offset sine delay plus dry signal");
    }
}

#endif
