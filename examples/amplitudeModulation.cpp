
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
    std::cout << "\n\tamplitude modulation example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;

    const double carrierFrequency = 330;
    const double modulatorFrequency = 30;
    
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
    
    SharedSource carrier
    = std::make_shared<LookupOscillator>(0.5,carrierFrequency,cosineTable);
    
    // modulator
    SharedSource modulator
    = std::make_shared<LookupOscillator>(0.5,modulatorFrequency,sineTable);

    // env. ranges 0 to 1
    SharedSource tremolo
    = std::make_shared<Multiply>(carrier, modulator);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(tremolo);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
    
    return 0;
}
