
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

    // input loop
    const std::string soundFile("../soundFiles/rickets_75_mono.wav");
    const int repetitions = 2;
    LookupTable sample(soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double duration = repetitions * sample.size() / sampleRate; // int * size_t / double
    TabPlay looper(&sample,true); //true for looping
    
    {
        // chorus parameters
        const std::vector<double> baseDelay {0.05, 0.03}; // seconds
        const std::vector<double> depth {0.0002, 0.0002}; // seconds
        const std::vector<double> modulationFrequency {4.9,       7.5};
        const double dryGain = 0.75, tapGain = 0.25/baseDelay.size();

        {
            std::cout << "\n\tdry input loop for comparison\n" << std::endl;

            MonoToStereo monoToStereo(&looper);

            GraphManager graphManager(&monoToStereo);
            graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
            
            Audio audio;
            audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
        }
        {
            std::cout << "\n\tchorus applied via class Chorus\n" << std::endl;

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
            std::cout << "\n\tidentical chorus effect assembled from Sources\n" << std::endl;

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
        std::cout << "\n\tclass VariableChorus\n\t(parameters controlled by Source input streams)\n\tIn this example, the rate is varied over time.\n\tIt goes up and then back down.\n" << std::endl;

        const double duration = 12;

        // chorus settings
        Constant baseDelay(0.005);
        Constant depth(baseDelay.value()); // 100% depth
        const double maxDelayNeeded = baseDelay.value() + depth.value();
        const double rateMin = 0, rateMax = 7;
        const double modulatorRate = 1./duration; // 1 cycle of modulation over the duration
        Constant dryGain(0.5); Constant tapGain(0.5);
        Constant chorusOutputGain(0.85);

        VariableChorus variableChorus(looper, dryGain, chorusOutputGain, wavetableSize, interpolation);
        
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


/*
std::vector<InterpolationStrategy> interpolationStrategies;

const unsigned int comparisons = 50;
for(unsigned int i=0; i<comparisons; ++i)
{
    interpolationStrategies.emplace_back(InterpolationStrategy::hermite);
    interpolationStrategies.emplace_back(InterpolationStrategy::linear);
}

for(auto const & interpolation : interpolationStrategies)
{
    // chorus settings
    Constant baseDelay(0.05);
    Constant depth(baseDelay.value()); // 100% depth
    const double maxDelayNeeded = baseDelay.value() + depth.value();
    Constant dryGain(0); Constant tapGain(0.5);
    Constant chorusOutputGain(1);
    const double rateMin = 5, rateMax = 5;
    
    const std::string soundFile("../soundFiles/rickets_75_mono.wav");
    const int repetitions = 1;
    
    // input loop
    LookupTable sample(soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double duration = repetitions * sample.size() / sampleRate; // int * size_t / double
    const double modulatorRate = 1./duration; // 1 cycle of modulation over the duration
    TabPlay looper(&sample,true); //true for looping
    
    if(interpolation==InterpolationStrategy::hermite)
    {
        std::cout << "\n\tHermite\n" << std::endl;
        }
        else if (interpolation==InterpolationStrategy::linear)
        {
            std::cout << "\n\tLinear\n" << std::endl;
        }
        else {assert(false);}
        
        VariableChorus variableChorus(looper, dryGain, chorusOutputGain, wavetableSize, interpolation);
        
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
*/