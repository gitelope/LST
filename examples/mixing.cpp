
#include <iostream>
#include <memory>
#include <vector>

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

#include "Source.hpp"
#include "VariableMixer.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "GraphManager.hpp"

#include <vector>
#include <deque>

int main()
{
    std::cout << "\n\tmixing example\n" << std::endl;

    const int sampleRate = 96000;
    const size_t framesPerBuffer = 256;
    const int channels = 2;
    const double duration = 30; //seconds
    const double masterGain = 1;
    const double f = 220; //base audible frequency
    const double f_low = 5; //base low frequency. will sound twice as fast as you might think.

    const std::vector<double> audibleFrequencies = {f, 5/4.*f, 3/2.*f, 2*f};
    const std::vector<double> lowFrequencies = {f_low, 5/4.*f_low,  3/2.*f_low, 2*f_low};
    //const std::vector<double> audibleFrequencies = {f, 2*f, 3*f, 4*f};
    //const std::vector<double> lowFrequencies = {0.1, 0.1, f_low, 0.11};
    
    const double lowestFrequency = f_low/20.;
    const size_t tableSize = sampleRate/lowestFrequency;

    WritableTable cosineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTable);

    WritableTable sineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

    VariableMixer mixer;

    auto tones = std::deque<LookupOscillator>();
    auto envelopes = std::deque<LookupOscillator>();
    
    const double gain = 1./audibleFrequencies.size();

    for(size_t i = 0; i < audibleFrequencies.size(); i++)
    {
        tones.emplace_back(1.,audibleFrequencies[i],&cosineTable);
        envelopes.emplace_back(gain,lowFrequencies[i],&sineTable); // 0 to 1 amplitude. values -1 to 1.
        mixer.AddSource(&tones.back(), &envelopes.back());
    }

    LookupOscillator mixerMasterGain(1.0,lowestFrequency,&sineTable); // 0 to 1 amplitude. values -1 to 1.

    mixer.SetMasterGain(&mixerMasterGain);

    MonoToStereo monoToStereo(&mixer);
    GraphManager graphManager(&monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    Audio audio;
    audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    
    return 0;
}
