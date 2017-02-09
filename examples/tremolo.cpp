
#include <iostream>
#include <memory>
#include <vector>

#include "Source.h"
#include "Audio.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "Constant.h"
#include "Add.h"
#include "Multiply.h"
#include "MonoToStereo.h"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int main()
{
    std::cout << "\n\ttremolo example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;
    
    const double signalAmp = 0.95;
    const double signalFrequency = 330;
    const double tremoloFrequency = 5;
    
    // mersenne twister white noise
    // SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    // sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    SharedSource tone
    = std::make_shared<LookupOscillator>(signalAmp,signalFrequency,cosineTable);
    
    // offset LFO oscillates between 0 and 1 when this equals 0.5
    // 0 to 2 x LFOamp is the range
    const double LFOamp = 0.5;

    SharedSource LFO
    = std::make_shared<LookupOscillator>(LFOamp,tremoloFrequency,sineTable);

    SharedSource offset
    = std::make_shared<Constant>(LFOamp);

    SharedSource offsetEnvelope
    = std::make_shared<Add>(LFO,offset);
    
    SharedSource tremolo
    = std::make_shared<Multiply>(tone,offsetEnvelope);

    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(tremolo);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
    
    return 0;
}
