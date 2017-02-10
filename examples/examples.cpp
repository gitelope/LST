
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

// LPF and HPF
void DemoNoise2();
void DemoNoise3();


int main()
{


    //DemoNoise();

    //DemoNoise2();
    //DemoNoise3();
    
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

void DemoNoise2()
{
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    const double duration = 5, masterGain = 0.40;
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    const size_t tableSize = 8192;
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);

    const double lowerCutoff = 200;
    const double higherCutoff = 10000;
    
    const double modulationFrequency = 12;
    
    const double a = (higherCutoff-lowerCutoff)/2.;
    
    SharedSource cosine
    = std::make_shared<LookupOscillator>(a,modulationFrequency,cosineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(lowerCutoff+a);
    
    SharedSource cutoffFrequency
    = std::make_shared<Add>(cosine,offset);
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<VariableLowpassFilter>(cutoffFrequency,1.0,whiteNoise);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(lowpassedWhiteNoise);
    
    monoToStereo->PrepareToPlay(sampleRate,framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoNoise3()
{
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    const double duration = 5, masterGain = 0.40;
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    const size_t tableSize = 8192;
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    const double lowerCutoff = 200;
    const double higherCutoff = 10000;
    
    const double modulationFrequency = 4;
    
    const double a = (higherCutoff-lowerCutoff)/2.;
    
    SharedSource cosine
    = std::make_shared<LookupOscillator>(a,modulationFrequency,cosineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(lowerCutoff+a);
    
    SharedSource cutoffFrequency
    = std::make_shared<Add>(cosine,offset);
    
    SharedSource highpassedWhiteNoise
    = std::make_shared<VariableHighpassFilter>(cutoffFrequency,1.0,whiteNoise);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(highpassedWhiteNoise);
    
    monoToStereo->PrepareToPlay(sampleRate,framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}

