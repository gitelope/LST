// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/AddConstant.hpp>
#include <LST/math/Multiply.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>

#include <chrono>
#include <thread>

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
    LookupTable sineTable (wavetableSize, interpolation);
    GenerateWavetable (WaveShape::SINE,sineTable);
    LookupTable cosineTable (wavetableSize, interpolation);
    GenerateWavetable (WaveShape::COSINE,cosineTable);

    LookupOscillator carrier (1., carrierFrequency, cosineTable);

    {
        Print ("ring modulation");

        //////////////////////////////////////
        const double modulatorAmplitude = 1.4;
        //////////////////////////////////////

        LookupOscillator modulator (modulatorAmplitude, modulatorFrequency, sineTable);

        Multiply ringModulation (carrier, modulator);

        MonoToStereo stereoUpmix (ringModulation);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    std::this_thread::sleep_for (500ms);

    {
        // AM synthesis
        Print ("AM synthesis");

        ////////////////////////////////////////////////////////////
        const double modulatorAmplitude = 1., modulatorOffset = 0.5;
        ////////////////////////////////////////////////////////////

        LookupOscillator modOscillator (modulatorAmplitude, modulatorFrequency, sineTable);
        AddConstant modulator (modOscillator, modulatorOffset);
        Multiply AM (carrier, modulator);

        MonoToStereo stereoUpmix (AM);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    return 0;
}

