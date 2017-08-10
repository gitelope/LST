
#include <iostream>
#include <vector>

#include "MonoToStereo.h"
#include "Audio.h"
#include "LookupTable.hpp"
#include "TabPlay.h"
#include "MultiTapDelay.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "Constant.h"
#include "VariableDelayTap.h"
#include "Chorus.h"
#include "VariableChorus.h"
#include "WhiteNoise.h"
#include "LowpassFilter.h"
#include "GraphManager.hpp"

int main()
{
    const size_t framesPerBuffer = 128, wavetableSize = 16384;
    const int channels = 2;
    const double chorusGain = 0.95, masterGain = 1.;
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    {
        const std::string soundFile("../soundFiles/rickets_75_mono.wav");
        const int repetitions = 2;

        const std::vector<double> baseDelay           {0.05,     0.03}; // seconds
        const std::vector<double> depth         {0.0002, 0.0002}; // seconds
        const std::vector<double> modulationFrequency {4.9,       7.5};
        const double dryGain = 0.5, tapGain = 0.5/baseDelay.size();
        /*
        const std::vector<double> baseDelay           {0.01,    0.006};
        const std::vector<double> depth               {0.00151, 0.001};
        const std::vector<double> modulationFrequency {1.0,     0.9  };
        const double dryGain = 0.5, tapGain = 0.5/baseDelay.size();
         */

        {
            std::cout << "\n\tclass Chorus\n" << std::endl;

            LookupTable sample(soundFile, interpolation);
            const double sampleRate = sample.sampleRate();
            const double duration = repetitions * sample.size() / sampleRate; // int * size_t / double
            TabPlay looper(&sample,true); //true for looping
            
            Chorus chorus(chorusGain, looper, wavetableSize, interpolation);
            chorus.CreateNewTap(dryGain, 0, 0, 0);
            for(size_t i = 0; i < baseDelay.size(); ++i)
                chorus.CreateNewTap(tapGain, baseDelay[i], depth[i], modulationFrequency[i]);
            
            MonoToStereo monoToStereo(&chorus);
            
            GraphManager graphManager(&monoToStereo);
            graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
            
            Audio audio;
            audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
        }
        {
            std::cout << "\n\tchorus assembled from Sources\n" << std::endl;

            LookupTable sample(soundFile, interpolation);
            const double sampleRate = sample.sampleRate();
            const double duration = repetitions * sample.size() / sampleRate; // int * size_t / double
            TabPlay looper(&sample,true); //true for looping

            MultiTapDelay multiTapDelay(looper, interpolation);
            
            Mixer mixer(chorusGain);
            
            LookupTable sineTable(wavetableSize, interpolation);
            GenerateWavetable(WaveShape::SINE,sineTable);
            
            std::deque<LookupOscillator> tapModulators;
            std::deque<Constant> baseTapLengthInSeconds;
            std::deque<Add> tapTimeInSeconds;
            std::deque<VariableDelayTap> taps;
            
            // create the variable delay taps
            for(size_t i=0; i < baseDelay.size(); ++i)
            {
                multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay[i] + depth[i]);
                assert(depth[i]<=baseDelay[i]);
                tapModulators.emplace_back(depth[i], modulationFrequency[i], &sineTable);
                baseTapLengthInSeconds.emplace_back(baseDelay[i]);
                tapTimeInSeconds.emplace_back(&baseTapLengthInSeconds.back(), &tapModulators.back());
                taps.emplace_back(multiTapDelay, tapTimeInSeconds.back());
                mixer.AddSource(taps.back(),tapGain);
            }

            mixer.AddSource(looper,dryGain); // dry signal
            
            MonoToStereo monoToStereo(&mixer);
            
            GraphManager graphManager(&monoToStereo);
            graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
            
            Audio audio;
            audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
        }
    }

    {
        std::cout << "\n\tclass VariableChorus\n" << std::endl;

        const double duration = 20;

        // lowpassed white noise input
        const double sampleRate = 96000;
        const double cutoffFrequency = 2000, filterOutputGain = 0.75;

        // chorus settings
        Constant baseDelay(0.01);
        Constant depth(baseDelay.value()); // 100% depth
        const double maxDelayNeeded = baseDelay.value() + depth.value();
        const double rateMin = 5, rateMax = 12;
        const double modulatorRate = 1./duration; // 1 cycle of modulation over the duration
        Constant dryGain(0.5);
        Constant tapGain(0.5);
        Constant chorusGain(1);

        // create noise generator, lowpass filter, and variable chorus
        WhiteNoise whiteNoise;
        LowpassFilter lowpassedWhiteNoise(cutoffFrequency, filterOutputGain, &whiteNoise);
        VariableChorus variableChorus(lowpassedWhiteNoise, dryGain, chorusGain, wavetableSize, interpolation);
        
        // adding a single variable tap
        LookupTable invertedCosineTable(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::INVERTED_COSINE,invertedCosineTable);
        LookupOscillator modulator((rateMax - rateMin)/2., modulatorRate, &invertedCosineTable);
        Constant offset((rateMax-rateMin)/2. + rateMin);
        Add timeVaryingRate(&offset,&modulator);
        variableChorus.CreateNewTap(tapGain, baseDelay, depth, timeVaryingRate);
        variableChorus.ReserveMaximumDelayInSeconds(maxDelayNeeded);

        MonoToStereo monoToStereo(&variableChorus);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    return 0;
}
