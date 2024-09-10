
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
using std::cout, std::endl;

int main()
{
    const double masterGain = 0.95;
    const int channels = 2, framesPerBuffer = 128;
    const auto interpolation = InterpolationStrategy::hermite;
    {
        // TabPlay: sample looping
        ////////////////////////////////////////////////////////////////////////////////////
        auto drumSample = readFromDisk ("../soundFiles/rickets_75_mono.wav", interpolation);
        const int repetitions = 2;
        ////////////////////////////////////////////////////////////////////////////////////

        const double sampleRate = drumSample.sampleRate();
        const double duration = repetitions * drumSample.size() / sampleRate;

        TabPlay looper (drumSample, true); // true for looping, false for a one-shot

        MonoToStereo stereoUpmix (looper);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        cout << "\n\t" << "TabPlay: wavetable looping\n" << endl;
        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        // VariableLookupOscillator:
        //     modulation of gain and playback speed of sinusoidal wavetable
        //////////////////////////////////////////
        const double duration = 8; // seconds
        const double modulationRate = 5/duration;
        const double gainFrequency = 20./duration;
        //////////////////////////////////////////

        const int sampleRate = 96000;

        const int wavetableSize = 16384;
        LookupTable cosineTable (wavetableSize, interpolation);
        GenerateWavetable (WaveShape::COSINE, cosineTable);
        LookupTable sineTable (wavetableSize, interpolation);
        GenerateWavetable (WaveShape::SINE, sineTable);

        LookupOscillator gain (1.0, gainFrequency, sineTable);

        LookupOscillator frequency (220, modulationRate, sineTable);

        VariableLookupOscillator lookupOscillator (gain, frequency, cosineTable);

        MonoToStereo stereoUpmix (lookupOscillator);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        cout << "\n\tVariableLookupOscillator: modulated gain and playback speed\n" << endl;
        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }

    return 0;
}
