
#include <iostream>
#include <memory>
#include <vector>

#include "Source.h"
#include "Audio.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "LookupOscillator2.h"
#include "Constant.h"
#include "Add.h"
#include "Multiply.h"
#include "MonoToStereo.h"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int main()
{
    std::cout << "\n\tfrequency modulation example\n" << std::endl;

    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 256, tableSize = 400;
    const double duration = 1, masterGain = 0.30;
    
    // simple FM modulation
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    SharedSource carrierFrequency
    = std::make_shared<Constant>(330.0);
    
    const double amp = 1.0, modulationFrequency = 110, depth =340.0;
    
    SharedSource modulator
    = std::make_shared<LookupOscillator>(depth,modulationFrequency,sineTable);
    
    SharedSource modulatedFrequency
    = std::make_shared<Add>(carrierFrequency,modulator);
    
    SharedSource fm
    = std::make_shared<LookupOscillator2>(amp,modulatedFrequency,sineTable);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(fm);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
    
    return 0;
}
