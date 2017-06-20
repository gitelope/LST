
#ifndef QuadChorusTests_hpp
#define QuadChorusTests_hpp

#include "QuadChorus.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "GraphManager.hpp"

void TestQuadChorus()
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

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot

        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, input, THRESHOLD));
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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

        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot

        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        //WritableTable sineTable(framesPerBuffer);
        //WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
        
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
        
        SampleTable table(input,sampleRate);
        TabPlay tabPlay(&table,false); //one shot
        
        QuadChorus chorus(wavetableSize);
        chorus.RegisterInput(&tabPlay);
        chorus.Set(gain, baseDelay, depth, frequency, wetDryMix);
        
        //WritableTable sineTable(framesPerBuffer);
        //WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
        
        GraphManager graphManager(&chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        assert(areEqual(output, correctOutput, THRESHOLD));
    }
}

#endif
