
#ifndef VariableQuadChorus_Tests_hpp
#define VariableQuadChorus_Tests_hpp

#include "VariableQuadChorus.h"
#include "Constant.h"
#include "LookupTable.hpp"
#include "TabPlay.h"
#include "LookupTable.hpp"
#include "GraphManager.hpp"

void TestVariableQuadChorus(TestLog & log)
{
    const double sampleRate = 48000;
    const size_t wavetableSize = 16384;

    const InterpolationStrategy interpolation = InterpolationStrategy::linear;
    {
        // pass-through, all dry
        Constant masterGain(1);

        Constant baseDelay(0);
        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(0);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        
        LookupTable inputTable(input, interpolation);
        TabPlay inputPlayer(&inputTable,false); //one shot

        VariableQuadChorus chorus(inputPlayer, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, input, THRESHOLD), "VariableQuadChorus - original signal (mix all wet)");
    }
    {
        // pass-through, all wet

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(0.5);

        Constant baseDelay(0);
        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        
        LookupTable table(input, interpolation);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, THRESHOLD), "VariableQuadChorus - original signal (mix all dry)");
    }
    {
        // constant single-sample delay
        Constant baseDelay(1./sampleRate);

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(0.5);

        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {0,8,6,7,5,3,0};
        
        LookupTable table(input, interpolation);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableQuadChorus - constant single-sample delay");
    }
    {
        // constant fractional delay
        Constant baseDelay = 0.75/sampleRate;
        
        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(0.5);

        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const std::vector<double> input
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const std::vector<double> correctOutput
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        LookupTable table(input, interpolation);
        TabPlay tabPlay(&table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableQuadChorus - constant fractional delay");
    }
    {
        // offset sine delay
        const std::vector<double> input
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(2.);

        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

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
        const std::vector<double> correctOutput
        {8,23,28,24,20,16,12,8};
        
        LookupTable table(input, interpolation);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableQuadChorus - offset sine delay");
    }
    {
        // fractional offset sine delay
        const std::vector<double> input
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(2.);

        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 1.0,0.5,1.0,1.5, 1.0,0.5,1.0,1.5
        // 1.5,1.0,0.5,1.0, 1.5,1.0,0.5,1.0
        // 0.5,1.0,1.5,1.0, 0.5,1.0,1.5,1.0
        
        //   0,   4,   7, 5.5,    5, 4.5,   3,1.5
        //   0, 7.5,   7, 6.5,    5, 3.5,   3,2.5
        //   0,   8, 6.5,   6,  5.5,   4, 2.5,  2
        //   4,   8, 7.5,   6,  4.5,   4, 3.5,  2
        //---------------------------------------
        //   4,27.5,  28,  24,   20,  16,  12,  8
        
        const std::vector<double> correctOutput
        {4,27.5,28,24,20,16,12,8};
        
        LookupTable table(input, interpolation);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);

        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableQuadChorus - fractional offset sine delay");
        
    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth
        
        const std::vector<double> input
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(2.);

        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        Constant wetDryMix(1.);

        const double maxRate = modulationRate.value();

        const std::vector<double> baseDelayValues
        {
            1.0/sampleRate,
            1.1/sampleRate,
            1.2/sampleRate,
            1.3/sampleRate,
            1.4/sampleRate,
            1.5/sampleRate,
            1.6/sampleRate,
            1.7/sampleRate
        };
        const double maxBaseDelay = * std::max_element(std::begin(baseDelayValues), std::end(baseDelayValues));

        LookupTable baseDelayTable(baseDelayValues, interpolation);
        TabPlay baseDelay(&baseDelayTable, false/*one-shot*/);
        
        // all the depth values at the zero-crossings
        // don't have any effect on the results since
        // depth * 0 = 0
        const std::vector<double> depthValues
        {
            0.7/sampleRate, // zero-crossing
            0.2/sampleRate,
            -0.6/sampleRate, // zero-crossing
            0.9/sampleRate,
            0.4/sampleRate, // zero-crossing
            0.3/sampleRate,
            -0.1/sampleRate, // zero-crossing
            0.5/sampleRate
        };
        const double maxDepth = * std::max_element(std::begin(depthValues), std::end(depthValues));

        LookupTable depthTable(depthValues, interpolation);
        TabPlay depth(&depthTable, false/*one-shot*/);

        // depth
        // 0.7, 0.2,-0.6, 0.9,  0.4, 0.3,-0.1, 0.5
        // *
        //   0,   1,   0,  -1,    0,   1,   0,  -1
        //   0,  -1,   0,   1,    0,  -1,   0,   1
        //   1,   0,  -1,   0,    1,   0,  -1,   0
        //  -1,   0,   1,   0,   -1,   0,   1,   0

        // base delay
        // 1.0, 1.1, 1.2, 1.3,  1.4, 1.5, 1.6, 1.7

        //   0, 0.2,   0,-0.9,    0, 0.3,   0,-0.5
        //   0,-0.2,   0, 0.9,    0,-0.3,   0, 0.5
        // 0.7,   0, 0.6,   0,  0.4,   0, 0.1,   0
        //-0.7,   0,-0.6,   0, -0.4,   0,-0.1,   0
        
        // delay
        // 1.0, 1.3, 1.2, 0.4,  1.4, 1.8, 1.6, 1.2
        // 1.0, 0.9, 1.2, 2.2,  1.4, 1.2, 1.6, 2.2
        // 1.7, 1.1, 1.8, 1.3,  1.8, 1.5, 1.7, 1.7
        // 0.3, 1.1, 0.6, 1.3,  1.0, 1.5, 1.5, 1.7
        
        // results
        //   0, 5.6, 7.2, 5.4,  5.4, 4.8, 3.6, 2.2
        //   0, 7.9, 7.2, 7.2,  5.4, 4.2, 3.6, 3.2
        //   0, 7.2, 7.8, 6.3,  5.8, 4.5, 3.7, 2.7
        // 5.6, 7.2, 6.6, 6.3,  5.0, 4.5, 3.5, 2.7
        //----------------------------------------
        // 5.6,27.9,28.8,25.2, 21.6,18.0,14.4,10.8

        const std::vector<double> correctOutput
        {5.6,27.9,28.8,25.2, 21.6,18.0,14.4,10.8};
        
        LookupTable table(input, interpolation);
        TabPlay tabPlay(&table,false); //one shot
        
        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation);
        chorus.SetAntiAliasing(false);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, THRESHOLD), "VariableQuadChorus - fractional offset sine delay. variable base delay and depth.");
    }
}

#endif
