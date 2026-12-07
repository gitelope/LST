// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <LST/sampling/table_lookup/VariableLookupOscillator.hpp>

using namespace lst;

int main()
{
    const double masterGain = 0.95;
    const int channels = 2, framesPerBuffer = 128;
    const auto interpolation = InterpolationStrategy::hermite;
    {
        Print ("TabPlay: wavetable looping");

        ////////////////////////////////////////////////////////////////////////////////////
        const auto file {soundFilePath ("rickets_75_mono.wav")};
        auto drumSample = readMono (file, interpolation);
        const int repetitions = 2;
        ////////////////////////////////////////////////////////////////////////////////////

        const double sampleRate = drumSample.sampleRate();
        const double duration = repetitions * drumSample.size() / sampleRate;

        TabPlay looper (drumSample, true); // true for looping, false for a one-shot

        MonoToStereo stereoUpmix (looper);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }
    {
        Print ("VariableLookupOscillator: modulated gain and playback speed of sinusoidal wavetable");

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
        Play (graphManager, masterGain, duration, channels);
    }

    return 0;
}

