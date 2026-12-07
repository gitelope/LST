// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/VariableMixer.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>

#include <list>

using namespace lst;

int main()
{
    Print ("VariableMixer: sinusoid inputs with sinusoidal amplitude modulation");

    ////////////////////////////////////////////////
    // audible frequencies
    const double f = 220;
    const Buffer audibleFrequencies {f, 5/4.*f, 3/2.*f, 2*f};

    // low frequencies for amplitude modulation
    // (will sound twice as fast as you might think since they go both up and down in one cycle.)
    const double f_low = 5;
    const Buffer lowFrequencies {f_low, 5/4.*f_low,  3/2.*f_low, 2*f_low};

    // frequency for modulating mix amplitude
    const double f_mix = f_low/20.;
    ////////////////////////////////////////////////

    const double duration = 8, masterGain = 1;

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 256;

    // generate sinusoidal wavetables
    const int wavetableSize = 16384;
    const auto interpolation = InterpolationStrategy::hermite;
    LookupTable cosineTable (wavetableSize, interpolation);
    GenerateWavetable (WaveShape::COSINE,cosineTable);
    LookupTable sineTable (wavetableSize, interpolation);
    GenerateWavetable (WaveShape::SINE,sineTable);

    LookupOscillator mixerMasterGain (1.0, f_mix, sineTable); // 0 to 1 amplitude. values -1 to 1.

    VariableMixer mixer (mixerMasterGain);

    // add tones and their envelopes to VariableMixer
    std::list<LookupOscillator> tones, envelopes;
    const double gain = 1./audibleFrequencies.size();
    for (int i = 0; i < audibleFrequencies.size(); i++)
    {
        tones.emplace_back (1.,audibleFrequencies[i],cosineTable);
        envelopes.emplace_back (gain,lowFrequencies[i],sineTable); // 0 to 1 amplitude. values -1 to 1.
        mixer.AddSource (tones.back(), envelopes.back());
    }

    MonoToStereo stereoUpmix (mixer);
    GraphManager graphManager (stereoUpmix);

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    Play (graphManager, masterGain, duration, channels);

    return 0;
}
