
#include <iostream>
#include <memory>

#include "Source.hpp"
#include "MonoToStereo.h"
#include "Audio.h"
#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "TabPlayExperimental.hpp"
#include "VariableLookupOscillator.h"
#include "LookupOscillator.h"
#include "GraphManager.hpp"

int main()
{
    const size_t wavetableSize = 16384;
    {
        std::cout << "\n\tTabPlay\n" << std::endl;
        // sample rate should match that of sound file in
        // order to play back at original speed.
        // (TabPlay plays one sample of sound file
        // per output sample.)
        const int channels = 2;
        const size_t framesPerBuffer = 128;
        const double duration = 4, masterGain = 0.95;
        
        LookupTableNew beat("../soundFiles/rickets_75_mono.wav");
        const double sampleRate = beat.sampleRate();
        //true for looping, false for a one-shot
        TabPlay oneShot(&beat,false);
        
        MonoToStereo monoToStereo(&oneShot);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    {
        std::cout << "\n\tTabPlayExperimental\n" << std::endl;
        // TabPlayExperimental has start and stop times (and includes infinite play option)
        
        const int framesPerBuffer = 128;
        const double duration = 11, masterGain = 0.95;
        const int channels = 2;
        
        // time in seconds to start and stop playback
        const double start = 0;
        const double stop = 0; // end <= 0 --> no limit other than looping (t/f)

        LookupTableNew beat("../soundFiles/rickets_75_mono.wav");
        const double sampleRate = beat.sampleRate();
        // true for looping, false for a one-shot
        TabPlayExperimental oneShot( &beat, true, start, stop );
        
        MonoToStereo monoToStereo(&oneShot);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    {
        std::cout << "\n\tVariableLookupOscillator\n" << std::endl;

        const int sampleRate = 96000;
        const size_t framesPerBuffer = 256;
        const int channels = 2;
        const double duration = 8; //seconds
        const double masterGain = 1;
        
        const double gainFrequency = 4./duration;

        LookupTableNew cosineTable(wavetableSize);
        GenerateWavetable(WaveShape::COSINE,cosineTable);

        LookupTableNew sineTable(wavetableSize);
        GenerateWavetable(WaveShape::SINE,sineTable);

        LookupOscillator gain(1.0, gainFrequency, &sineTable);

        //will go up and down. the first half of a sine cycle.
    
        const double modulationRate = 1./duration;
        
        LookupOscillator frequency(440., modulationRate, &sineTable);
        VariableLookupOscillator lookupOscillator(&gain, &frequency, &cosineTable);
        
        MonoToStereo monoToStereo(&lookupOscillator);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    return 0;
}
