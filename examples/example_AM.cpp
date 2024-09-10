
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
using std::cout, std::endl;

int main()
{
    /////////////////////////////////////////////////////////////
    const double carrierFrequency = 220, modulatorFrequency = 85;
    /////////////////////////////////////////////////////////////

    const double duration = 4, masterGain = 0.95;

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;

    const int wavetableSize = 4096;
    const auto interpolation = InterpolationStrategy::hermite;
    LookupTable sineTable {wavetableSize, interpolation};
    GenerateWavetable (WaveShape::SINE,sineTable);
    LookupTable cosineTable {wavetableSize, interpolation};
    GenerateWavetable (WaveShape::COSINE,cosineTable);

    LookupOscillator carrier {1., carrierFrequency, cosineTable};

    {
        // ring modulation
        cout << "\n\tring modulation\n" << endl;

        //////////////////////////////////////
        const double modulatorAmplitude = 1.4;
        //////////////////////////////////////

        LookupOscillator modulator {modulatorAmplitude, modulatorFrequency, sineTable};

        Multiply ringModulation {carrier, modulator};

        MonoToStereo stereoUpmix {ringModulation};
        GraphManager graphManager {stereoUpmix};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio {channels, sampleRate, framesPerBuffer};
        audio.Play (graphManager, masterGain, duration);
    }
    {
        // AM synthesis
        cout << "\n\tAM synthesis\n" << endl;

        ////////////////////////////////////////////////////////////
        const double modulatorAmplitude = 1., modulatorOffset = 0.5;
        ////////////////////////////////////////////////////////////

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

