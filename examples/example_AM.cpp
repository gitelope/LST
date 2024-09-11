
#include <iostream>
#include <chrono>
#include <thread>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <math/Multiply.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>
#include "helper_functions.hpp"

using namespace std::chrono_literals;
using namespace lst;

int main()
{
    /////////////////////////////////////////////////////////////
    const double carrierFrequency = 220, modulatorFrequency = 57;
    /////////////////////////////////////////////////////////////

    const double duration = 3, masterGain = 0.3;

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;

    const int wavetableSize = 4096;
    const auto interpolation = InterpolationStrategy::hermite;
    LookupTable sineTable {wavetableSize, interpolation};
    GenerateWavetable (WaveShape::SINE,sineTable);
    LookupTable cosineTable {wavetableSize, interpolation};
    GenerateWavetable (WaveShape::COSINE,cosineTable);

    LookupOscillator carrier {1., carrierFrequency, cosineTable};

    {
        Print ("ring modulation");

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
    std::this_thread::sleep_for (500ms);
    {
        // AM synthesis
        Print ("AM synthesis");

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

