
#include <iostream>
using std::cout;
using std::endl;

#include <string>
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
    cout << "\n\ttremolo example\n" << endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;
    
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
    = std::make_shared<LookupOscillator>(0.5,330,cosineTable);
    
    // modulator
    SharedSource envelope
    = std::make_shared<LookupOscillator>(0.5,5,sineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(0.5);
    
    SharedSource offsetEnvelope
    = std::make_shared<Add>(envelope,offset);
    
    SharedSource tremolo
    = std::make_shared<Multiply>(tone,offsetEnvelope); // env. ranges 0 to 1
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(tremolo);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
    
    return 0;
}
