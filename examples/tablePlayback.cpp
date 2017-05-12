
#include <iostream>
#include <memory>

#include "Source.hpp"
#include "MonoToStereo.h"
#include "Audio.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "TabPlayExperimental.hpp"
#include "VariableLookupOscillator.h"
#include "LookupOscillator.h"
#include "WritableTable.h"
#include "LookupTable.h"
#include "WaveformGenerator.h"
#include "GraphManager.hpp"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int main()
{
    std::cout << "\n\tTabPlay\n" << std::endl;
    {
        // sample rate should match that of sound file in
        // order to play back at original speed.
        // (TabPlay plays one sample of sound file
        // per output sample.)
        const int sampleRate = 44100, channels = 2;
        const size_t framesPerBuffer = 128;
        const double duration = 4, masterGain = 0.95;
        
        //sampling with TabPlay
        auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        //true for looping, false for a one-shot
        SharedSource oneShot = std::make_shared<TabPlay>(beat,false);
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(oneShot);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    std::cout << "\n\tTabPlayExperimental\n" << std::endl;
    {
        // testing out new TabPlayExperimental with new
        // start and stop times (including infinite play)
        
        const int sampleRate = 44100, framesPerBuffer = 128;
        const double duration = 11, masterGain = 0.95;
        const int channels = 2;
        
        // time in seconds to start and stop playback
        const double start = 0;
        const double stop = 0; // end <= 0 --> no limit other than looping (t/f)
        
        // sampling with TabPlay
        auto beat
        = std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        // true for looping, false for a one-shot
        SharedSource oneShot
        = std::make_shared<TabPlayExperimental>( beat, true, start, stop );
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(oneShot);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tVariableLookupOscillator\n" << std::endl;
    {
        const int sampleRate = 96000;
        const size_t framesPerBuffer = 256;
        const int channels = 2;
        const double duration = 8; //seconds
        const double masterGain = 1;
        
        const double gainFrequency = 4./duration;
        
        //change this!!
        const double lowestFrequency = gainFrequency;
        
        const size_t tableSize = sampleRate/lowestFrequency;
        
        //cosine table
        auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
        auto cosineTable = SharedLookupTable(cosineTableTemp);
        
        //sine table
        auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
        auto sineTable = SharedLookupTable(sineTableTemp);

        SharedSource gain
        = std::make_shared<LookupOscillator>(1.0,gainFrequency, sineTable);
        
        //don't change this.
        //will go up and down. the first half of a sine period.
        //if you let it go negative, the lookup won't do anything useful. i suppose it's the negative phase incrementing (decrementing)
        
        //could LookupOscialltorV do something useful with negative frequencies?
        //assert(false); //so that I address the above issue.
        
        const double modulationRate = 1./duration;
        
        SharedSource frequency
        = std::make_shared<LookupOscillator>(440.,modulationRate, sineTable);
        
        SharedSource lookupOscillator = std::make_shared<VariableLookupOscillator>(gain,frequency,cosineTable);
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(lookupOscillator);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    return 0;
}
