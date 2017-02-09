
#include <iostream>
#include <memory>
#include <vector>

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

#include "Source.h"
#include "VariableMixer.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "MonoToStereo.h"
#include "Audio.h"

int main()
{
    std::cout << "\n\tmixing example\n" << std::endl;

    const int sampleRate = 96000;
    const size_t framesPerBuffer = 256;
    const int channels = 2;
    const double duration = 30; //seconds
    const double masterGain = 1;
    const double f = 220; //base audible frequency
    const double f_low = 0.5; //base low frequency. will sound twice as fast as you might think.
    
    const std::vector<double> audibleFrequencies = {f, 5/4.*f, 3/2.*f, 2*f};
    const std::vector<double> lowFrequencies = {f_low, 5/4.*f_low,  3/2.*f_low, 2*f_low};
    
    const double lowestFrequency = f_low/20.;
    
    const size_t tableSize = sampleRate/lowestFrequency;
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    //sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    auto mixer = std::make_shared<VariableMixer>();
    
    const double gain = 1./audibleFrequencies.size();
    for(size_t i = 0; i < audibleFrequencies.size(); i++)
    {
        SharedSource tone
        = std::make_shared<LookupOscillator>(gain,audibleFrequencies[i],cosineTable);
        SharedSource variableGain
        = std::make_shared<LookupOscillator>(f_low/lowFrequencies[i],lowFrequencies[i],sineTable); // 0 to 1 amplitude. values -1 to 1.
        mixer->AddSource(tone, variableGain);
    }
    
    SharedSource mixerMasterGain
    = std::make_shared<LookupOscillator>(1.0,lowestFrequency,sineTable); // 0 to 1 amplitude. values -1 to 1.
    
    mixer->SetMasterGain(mixerMasterGain);
    
    SharedSource mixerUpcast(mixer);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(mixerUpcast);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
    
    return 0;
}
