
#ifndef Chorus_Tests_hpp
#define Chorus_Tests_hpp

#include <delay/Chorus.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestChorus (TestLog & log, const double threshold)
{
    const size_t wavetableSize = 16384;
    const double sampleRate = 48000;
    {
        // pass-through
        const double dryGain = 0;
        const double tapGain = 1;
        const double baseDelay = 0;
        const double depth = 0;
        const double frequency = 0;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Chorus chorus(tabPlay, dryGain, wavetableSize, lst::InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, input, threshold), "Chorus - original signal");
    }
    {
        // single-sample delay
        const double dryGain = 0;
        const double tapGain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0;
        const double frequency = 0;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {0,8,6,7,5,3,0};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Chorus chorus(tabPlay, dryGain, wavetableSize, lst::InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "Chorus - constant single-sample delay");
        
    }
    {
        // fractional delay
        const double dryGain = 0;
        const double tapGain  = 1;
        const double baseDelay = 0.75/sampleRate;
        const double depth = 0;
        const double frequency = 0;
        
        const auto input = std::vector<double>
        {8,6,7,5,3,0,9};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>
        {2.,7.5,6.25,6.5,4.5,2.25,2.25};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        lst::Chorus chorus(tabPlay, dryGain, wavetableSize, lst::InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "Chorus - constant fractional delay");
        
    }
    {
        // offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        const double dryGain = 0;
        const double tapGain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 1./sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const auto correctOutput = std::vector<double>
        {0,0,7,5,5,5,3,1};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::Chorus chorus(tabPlay,dryGain, wavetableSize, lst::InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);

        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "Chorus - offset sine delay");
        
    }
    {
        // fractional offset sine delay
        const auto input = std::vector<double>
        {8,7,6,5,4,3,2,1};
        const size_t framesPerBuffer = input.size();

        const double dryGain = 0;
        const double tapGain = 1.;
        const double baseDelay = 1./sampleRate;
        const double depth = 0.5/sampleRate;
        const double frequency = 2.*sampleRate/framesPerBuffer;
        
        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        
        const auto correctOutput = std::vector<double>
        {0,4,7,5.5, 5,4.5,3,1.5};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::Chorus chorus(tabPlay, dryGain, wavetableSize, lst::InterpolationStrategy::linear);
        chorus.CreateNewTap(tapGain,baseDelay,depth,frequency);

        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "Chorus - fractional offset sine delay");
        
    }
    {
        // 5 taps at once. setting master gain.

        const double dryGain = 2;
        const double tapGain = 2;
        const auto input = std::vector<double>
        {8,6,7,5, 3,0,9,1};
        const size_t framesPerBuffer = input.size();
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay tabPlay(table,false); //one shot
        
        lst::Chorus chorus(tabPlay, dryGain, wavetableSize, lst::InterpolationStrategy::linear);

        // gain, base delay, depth, frequency

        // dry
        // 8,6,7,5,3,0,9,1

        // 1-sample delay
        // 0,8,6,7,5,3,0,9
        chorus.CreateNewTap(tapGain,1./sampleRate,0.,0.);
        // fractional delay (0.75 samples)
        // 2.,7.5,6.25,6.5, 4.5,2.25,2.25,7
        chorus.CreateNewTap(tapGain, 0.75/sampleRate, 0, 0);
        // offset sine delay
        // (delay in samples: 1,2,1,0, 1,2,1,0)
        // 0,0,6,5, 5,5,0,1
        chorus.CreateNewTap(tapGain, 1./sampleRate, 1./sampleRate, 2.*sampleRate/framesPerBuffer);
        // fractional offset sine delay
        // (delay in samples
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 0,  4,  6,  6,   5,  4,  0,  5
        chorus.CreateNewTap(tapGain, 1./sampleRate, 0.5/sampleRate, 2.*sampleRate/framesPerBuffer);

        // correct output
        //
        //   8,  6,   7,    5,    3,   0,    9,    1
        // + 0,  8,   6,    7,    5,   3,    0,    9
        // + 2,  7.5, 6.25, 6.5,  4.5, 2.25, 2.25, 7
        // + 0,  0,   6,    5,    5,   5,    0,    1
        // + 0,  4,   6,    6,    5,   4,    0,    5
        // -----------------------------------------
        //  10  25.5 31.25 29.5  22.5 14.25 11.25 23

        // x2
        // 20 51 62.5 59 45 28.5 22.5 46
        std::vector<double> correctOutput
        {20, 51, 62.5, 59, 45, 28.5, 22.5, 46};
        lst::GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold), "Chorus - 5 taps at once + setting master gain");
    }
}

#endif
