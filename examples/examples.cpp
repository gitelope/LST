
#include <iostream>
using std::cout;
using std::endl;

#include <string>
#include <memory>
#include <vector>

#include "Source.h"

#include "Audio.h"

#include "Add.h"
#include "Constant.h"

#include "WritableTable.h"
#include "LookupTable.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "TabPlayExperimental.hpp"
#include "LookupOscillator.h"
#include "LookupOscillator2.h"
#include "VariableLookupOscillator.h"

#include "WaveformGenerator.h"
#include "WhiteNoise.h"

#include "HighpassFilter.h"
#include "LowpassFilter.h"
#include "VariableLowpassFilter.h"
#include "VariableHighpassFilter.h"

#include "Multiply.h"
#include "MonoToStereo.h"
#include "Mixer.h"
#include "VariableMixer.h"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

// noise
void DemoNoise();


int main()
{


    //DemoNoise();
    
    return 0;
}



void DemoNoise()
{
    cout << "\nwhite noise demo uses mersenne twister\n" << endl;
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    const double duration = 5, masterGain = 0.40;
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    const double cutoffFrequency = 1000;
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,whiteNoise);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(lowpassedWhiteNoise);
    
    monoToStereo->PrepareToPlay(sampleRate,framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    audio.RunStreamForDuration(duration);
}



