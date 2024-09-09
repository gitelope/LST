
#include <iostream>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <math/Multiply.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

using namespace lst;

int main()
{
    const double carrierFrequency = 220, modulatorFrequency = 85;
    const double duration = 4, masterGain = 0.95;
    const int tableSize = 4096;
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    {
        std::cout << "\n\tring modulation\n" << std::endl;

        const double modulatorAmplitude = 1.4;

        LookupTable sineTable {tableSize, InterpolationStrategy::hermite};
        GenerateWavetable (WaveShape::SINE,sineTable);

        LookupTable cosineTable {tableSize, InterpolationStrategy::hermite};
        GenerateWavetable (WaveShape::COSINE,cosineTable);

        LookupOscillator carrier {1., carrierFrequency, cosineTable};
        LookupOscillator modulator {modulatorAmplitude, modulatorFrequency, sineTable};

        Multiply ringMod {carrier, modulator};
        MonoToStereo stereoUpmix {ringMod};
        GraphManager graphManager {stereoUpmix};

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        AudioPlayer audio {channels, sampleRate, framesPerBuffer};
        audio.Play (graphManager, masterGain, duration);
    }
    {
        std::cout << "\n\tAM synthesis\n" << std::endl;

        const double modulatorAmplitude = 1., modulatorOffset = 0.5;

        LookupTable sineTable {tableSize, InterpolationStrategy::hermite};
        GenerateWavetable (WaveShape::SINE,sineTable);

        LookupTable cosineTable {tableSize, InterpolationStrategy::hermite};
        GenerateWavetable (WaveShape::COSINE,cosineTable);

        LookupOscillator carrier {1., carrierFrequency, cosineTable};

        LookupOscillator modOscillator {modulatorAmplitude, modulatorFrequency, sineTable};
        Constant modOffset {modulatorOffset};
        Add modulator {modOscillator, modOffset};

        Multiply AM {carrier, modulator};
        MonoToStereo stereoUpmix {AM};
        GraphManager graphManager {stereoUpmix};

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        AudioPlayer audio {channels, sampleRate, framesPerBuffer};
        audio.Play (graphManager, masterGain, duration);
    }

    return 0;
}
