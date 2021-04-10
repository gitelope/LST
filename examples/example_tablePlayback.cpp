
#include <iostream>
#include "lst/LookupTable.hpp"
#include "lst/TabPlay.hpp"
#include "lst/TabPlayExperimental.hpp"
#include "lst/LookupOscillator.hpp"
#include "lst/VariableLookupOscillator.hpp"
#include "lst/MonoToStereo.hpp"
#include "lst/GraphManager.hpp"
#include "lst/AudioPlayer.hpp"

int main()
{
    const size_t wavetableSize = 16384;
    const unsigned int channels = 2;
    const size_t framesPerBuffer = 128;
    const double masterGain = 0.95;

    const auto interpolation = lst::InterpolationStrategy::hermite;
    {
        std::cout << "\n\tTabPlay\n" << std::endl;
        // sample rate should match that of sound file in
        // order to play back at original speed.
        // (TabPlay plays one sample of sound file
        // per output sample.)
        
        const double duration = 4;
        
        lst::LookupTable beat("../soundFiles/rickets_75_mono.wav", interpolation);
        const double sampleRate = beat.sampleRate();
        //true for looping, false for a one-shot

        lst::TabPlay oneShot(beat,false);
        lst::MonoToStereo stereoUpmix(oneShot);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    {
        std::cout << "\n\tTabPlayExperimental\n" << std::endl;
        // TabPlayExperimental has start and stop times (and includes infinite play option)

        const double duration = 11;
		const double gain = 1;
        
        // time in seconds to start and stop playback
        const double start = 0;
        const double stop = 0; // end <= 0 --> no limit other than looping (t/f)

        lst::LookupTable beat("../soundFiles/rickets_75_mono.wav", interpolation);
        const double sampleRate = beat.sampleRate();
        const bool repeat = true;

        // true for looping, false for a one-shot
        lst::TabPlayExperimental oneShot(beat, gain, repeat, start, stop);
        lst::MonoToStereo stereoUpmix(oneShot);
        lst::GraphManager graphManager(stereoUpmix);
        
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    {
        std::cout << "\n\tVariableLookupOscillator\n" << std::endl;

        const int sampleRate = 96000;
        const double duration = 8; //seconds

        const double modulationRate = 1./duration;
        const double gainFrequency = 4./duration;

        lst::LookupTable cosineTable(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::COSINE,cosineTable);

        lst::LookupTable sineTable(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::SINE,sineTable);

        lst::LookupOscillator gain(1.0, gainFrequency, sineTable);
        
        lst::LookupOscillator frequency(440., modulationRate, sineTable);

        lst::VariableLookupOscillator lookupOscillator(gain, frequency, cosineTable);
        lst::MonoToStereo stereoUpmix(lookupOscillator);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
