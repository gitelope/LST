
#include <iostream>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <sampling/table lookup/VariableLookupOscillator.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

using namespace lst;

int main()
{
    const size_t wavetableSize = 16384;
    const unsigned int channels = 2;
    const size_t framesPerBuffer = 128;
    const double masterGain = 0.95;

    const auto interpolation = InterpolationStrategy::hermite;
    {
        std::cout << "\n\tTabPlay\n" << std::endl;
        // sample rate should match that of sound file in
        // order to play back at original speed.
        // (TabPlay plays one sample of sound file
        // per output sample.)

        const double duration = 4;

        auto beat = readFromDisk ("../soundFiles/rickets_75_mono.wav", interpolation);
        const double sampleRate = beat.sampleRate();
        //true for looping, false for a one-shot

        TabPlay oneShot(beat,false);
        MonoToStereo stereoUpmix(oneShot);
        GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    {
        std::cout << "\n\tVariableLookupOscillator\n" << std::endl;

        const int sampleRate = 96000;
        const double duration = 8; //seconds

        const double modulationRate = 1./duration;
        const double gainFrequency = 4./duration;

        LookupTable cosineTable(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::COSINE,cosineTable);

        LookupTable sineTable(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::SINE,sineTable);

        LookupOscillator gain(1.0, gainFrequency, sineTable);

        LookupOscillator frequency(440., modulationRate, sineTable);

        VariableLookupOscillator lookupOscillator(gain, frequency, cosineTable);
        MonoToStereo stereoUpmix(lookupOscillator);
        GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
