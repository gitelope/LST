
#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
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
#include "GraphManager.hpp"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int main()
{
    std::cout << "\n\tfrequency modulation example\n" << std::endl;
    const double carrierFrequency = 330, modulationFrequency = 110;
    const double depth = 340.0, amp = 1.0;
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 256, tableSize = 400;
    const double duration = 2, masterGain = 0.30;

    // simple FM modulation
    WritableTable sineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
    Constant Fc(carrierFrequency);
    LookupOscillator modulator(depth,modulationFrequency,&sineTable);
    Add modulatedFrequency(&Fc,&modulator);
    LookupOscillator2 FM(amp,&modulatedFrequency,&sineTable);

    MonoToStereo monoToStereo(&FM);
    GraphManager graphManager(&monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    Audio audio;
    audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    
    return 0;
}
