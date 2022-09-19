
#include <iostream>
#include <sampling/LookupTable.hpp>
#include <sampling/FileIO.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <sampling/table lookup/VariableLookupOscillator.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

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
        
        auto beat = lst::readFromDisk ("../soundFiles/rickets_75_mono.wav", interpolation);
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
