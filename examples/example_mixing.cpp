
#include <iostream>
#include <vector>
#include <list>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/VariableMixer.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>

using namespace lst;

int main()
{
    std::cout << "\n\tVariableMixer example\n\tusing sinusoids and sinusoidal amplitude modulation\n" << std::endl;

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

    const double duration = 10, masterGain = 1;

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

    AudioPlayer audio (channels, sampleRate, framesPerBuffer);
    audio.Play (graphManager, masterGain, duration);

    return 0;
}
