
#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "VariableMixer.hpp"
#include "LookupTable.hpp"
#include "LookupOscillator.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "GraphManager.hpp"

#include <vector>
#include <deque>

int main()
{
    std::cout << "\n\tmixing example\n" << std::endl;

    const int sampleRate = 96000;
    const size_t wavetableSize = 16384;
    const size_t framesPerBuffer = 256;
    const int channels = 2;
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    
    const double duration = 10; //seconds
    const double masterGain = 1;
    const double f = 220; //base audible frequency
    const double f_low = 5; //base low frequency. will sound twice as fast as you might think.

    const std::vector<double> audibleFrequencies = {f, 5/4.*f, 3/2.*f, 2*f};
    const std::vector<double> lowFrequencies = {f_low, 5/4.*f_low,  3/2.*f_low, 2*f_low};
    //const std::vector<double> audibleFrequencies = {f, 2*f, 3*f, 4*f};
    //const std::vector<double> lowFrequencies = {0.1, 0.1, f_low, 0.11};
    
    const double lowestFrequency = f_low/20.;

    LookupTable cosineTable(wavetableSize, interpolation);
    GenerateWavetable(WaveShape::COSINE,cosineTable);

    LookupTable sineTable(wavetableSize, interpolation);
    GenerateWavetable(WaveShape::SINE,sineTable);
    
    LookupOscillator mixerMasterGain(1.0,lowestFrequency,sineTable); // 0 to 1 amplitude. values -1 to 1.

    VariableMixer mixer(mixerMasterGain);

    std::deque<LookupOscillator> tones;
    std::deque<LookupOscillator> envelopes;
    
    const double gain = 1./audibleFrequencies.size();

    for(size_t i = 0; i < audibleFrequencies.size(); i++)
    {
        tones.emplace_back(1.,audibleFrequencies[i],cosineTable);
        envelopes.emplace_back(gain,lowFrequencies[i],sineTable); // 0 to 1 amplitude. values -1 to 1.
        mixer.AddSource(tones.back(), envelopes.back());
    }

    MonoToStereo monoToStereo(mixer);
    GraphManager graphManager(monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    AudioPlayer audio;
    audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    
    return 0;
}
