
#include <iostream>
#include <memory>
#include <cassert>

#include "Source.hpp"
#include "SampleTable.h"
#include "TabPlay.h"
#include "MultiTapDelay.h"
#include "Mixer.h"
#include "Constant.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "Add.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "Chorus.h"
#include "QuadChorus.h"
#include "VariableQuadChorus.h"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\n\tquad-chorus assembled from Sources (no Choruses used)\n" << std::endl;
    {
        SampleTable sample("rickets_75_mono.wav");
        const int sampleRate = 44100;
        //auto sample = std::make_shared<SampleTable>("10_A4_long_9.2s_env_1.wav"); const int sampleRate = 48000;
        const int channels = 2, framesPerBuffer = 128;
        const double duration = 1, masterGain = 0.95;
        
        const size_t tableSize = 4096; //sine table for generating variable tap time
        
        TabPlay looper(&sample,true); //true for looping
        MultiTapDelay multiTapDelay;
        multiTapDelay.RegisterSource(&looper);
        
        Mixer mixer;
        
        const double chorusDepth = 0.001; //seconds
        const double baseDelay = 0.010; //seconds
        assert(chorusDepth<=baseDelay);
        Constant baseTapLengthInSeconds(baseDelay);
        
        //what's the correct minimum value for this?
        //some function of chorus depth and buffer size?
        //if the buffer size in seconds is greater than chorusDepth, maybe then it is relevant.
        const double delayLineLengthInSeconds = 2 * baseDelay; //chorusDepth instead of baseDelay
        multiTapDelay.ReportDelayTapInSeconds(delayLineLengthInSeconds);
        const double modulationFrequency = 2.0; //Hz
        const double dryGain = 0.5;
        const double wetGain = 0.125;

        Constant zero(0); // no delay for the dry tap. should i be using this for the other taps as I am now?

        // the four waveforms (of the apocalypse)
        WritableTable sine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sine);
        WritableTable invertedSine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_SINE,invertedSine);
        WritableTable cosine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosine);
        WritableTable invertedCosine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,invertedCosine);

        std::vector<LookupOscillator> modulators
        {
            // dry signal
            {0,           modulationFrequency, &sine},
            // wet taps
            {chorusDepth, modulationFrequency, &sine},
            {chorusDepth, modulationFrequency, &invertedSine},
            {chorusDepth, modulationFrequency, &cosine},
            {chorusDepth, modulationFrequency, &invertedCosine}
        };
        std::vector<Add> tapTimes // in seconds
        {
            {&zero,                   &modulators[0]}, // dry
            {&baseTapLengthInSeconds, &modulators[1]},
            {&baseTapLengthInSeconds, &modulators[2]},
            {&baseTapLengthInSeconds, &modulators[3]},
            {&baseTapLengthInSeconds, &modulators[4]}
        };
        std::vector<VariableDelayTap> variableDelayTaps
        {
            {&multiTapDelay, &tapTimes[0]}, // dry
            {&multiTapDelay, &tapTimes[1]},
            {&multiTapDelay, &tapTimes[2]},
            {&multiTapDelay, &tapTimes[3]},
            {&multiTapDelay, &tapTimes[4]}
        };

        mixer.AddSource(&variableDelayTaps[0], dryGain); // dry signal
        mixer.AddSource(&variableDelayTaps[1], wetGain); // sine tap
        mixer.AddSource(&variableDelayTaps[2], wetGain); // inverted sine tap
        mixer.AddSource(&variableDelayTaps[3], wetGain); // cosine tap
        mixer.AddSource(&variableDelayTaps[4], wetGain); // inverted cosine tap

        MonoToStereo monoToStereo(&mixer);
        GraphManager graphManager(&monoToStereo); graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio; audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tquad-chorus made from Choruses\n" << std::endl;
    {
        const int channels = 2;
        const double masterGain = 1;
        const double duration = 1; //seconds

        SampleTable sample("rickets_75_mono.wav");
        const int sampleRate = 44100;
        
        const size_t framesPerBuffer = 128;
        TabPlay looper(&sample,true); //true for looping
        
        const auto lowestFrequency = 0.5;
        Chorus chorus(lowestFrequency);
        chorus.RegisterInput(&looper);
        
        const double depth = 0.001; //seconds
        const double baseDelay = 0.01; //seconds
        const double frequency = 1.0;
        assert(depth<=baseDelay);
        
        //gain, baseDelay(s), depth(s), frequency
        chorus.CreateNewTap(0.5, 0, 0, 0);  //dry tap

        // wet taps
        const double tapGain = 0.5/4.; //assuming 50/50 wet/dry
        const size_t tableSize = 4096;

        const std::vector<WaveformGenerator::Shapes> waveShapes =
        {
            WaveformGenerator::Shapes::SINE,
            WaveformGenerator::Shapes::INVERTED_SINE,
            WaveformGenerator::Shapes::COSINE,
            WaveformGenerator::Shapes::INVERTED_COSINE
        };

        std::vector<WritableTable> waveforms
        = {tableSize, tableSize, tableSize, tableSize};

        for(size_t i = 0; i<waveforms.size(); ++i)
        {
             WaveformGenerator::Generate(waveShapes[i], waveforms[i]);
        }

        for(auto & eachWaveform : waveforms)
        {
            chorus.CreateNewTapWithWaveform(tapGain, baseDelay,  depth, frequency, &eachWaveform);
        }

        MonoToStereo monoToStereo(&chorus); // upmix to stereo
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tQuadChorus class\n" << std::endl;
    {
        const int channels = 2;
        const double masterGain = 1, duration = 1; // seconds
        const size_t framesPerBuffer = 128;
        const auto lowestFrequency = 0.5;
        
        const double depth = 0.001, baseDelay = 0.01; // seconds, seconds
        const double rate = 1.0; // Hz
        const double wetDryMix = 0.5;

        SampleTable sample("rickets_75_mono.wav");
        const int sampleRate = 44100;
        TabPlay looper(&sample,true); //true for looping

        QuadChorus quadChorus(lowestFrequency);
        quadChorus.RegisterInput(&looper);

        assert(depth<=baseDelay);

        quadChorus.SetDepth(depth);
        quadChorus.SetBaseDelay(baseDelay);
        quadChorus.SetRate(rate);
        quadChorus.SetWetDryMix(wetDryMix);

        MonoToStereo monoToStereo(&quadChorus);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    std::cout << "\n\tVariableQuadChorus class\n" << std::endl;
    {
        const int channels = 2;
        const double masterGain = 1;
        const double duration = 30; //seconds
        const double sampleRate = 44100;
        const size_t framesPerBuffer = 128;
        
        //chorus parameters
        const double wetDryMix_ = 0.5;
        const double baseDelay_ = 0.01; //0.01; //sec
        const double depth_ = baseDelay_; //100% depth
        //const double rate_ = 0.1; //Hz
        const double rateMin = 0.1, rateMax = 12;
        const double lowestFrequency = rateMin;
        
        VariableQuadChorus chorus(lowestFrequency);
        
        //beat loop
        //sampling with TabPlay
        SampleTable beat("rickets_75_mono.wav");
        TabPlay tabPlay(&beat,true); //true for looping, false for a one-shot
        chorus.SetInput(&tabPlay);
        
        //    {
        //        //white noise input
        //        SharedSource whiteNoise = std::make_shared<WhiteNoise>();
        //        const double cutoffFrequency = 2000; //Hz
        //        SharedSource lowpassedWhiteNoise
        //        = std::make_shared<LowpassFilter>(cutoffFrequency,1.0,whiteNoise);
        //        chorus->SetInput(lowpassedWhiteNoise);
        //    }
        
        //set chorus control inputs
        Constant wetDryMix(wetDryMix_);
        chorus.SetWetDryMix(&wetDryMix);

        Constant baseDelay(baseDelay_);
        chorus.SetBaseDelay(&baseDelay);

        Constant depth(depth_);
        chorus.SetDepth(&depth);

        //static rate
        //SharedSource rate = std::make_shared<Constant>(rate_);
        //chorus->SetRate(rate);
        
        //dynamic rate
        const std::size_t tableSize = sampleRate / rateMin;
        WritableTable invertedCosine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,invertedCosine);
        const double modulatorRate = 1./duration;
        LookupOscillator modulator((rateMax - rateMin)/2., modulatorRate, &invertedCosine);
        Constant offset((rateMax-rateMin)/2. + rateMin);
        Add timeVaryingRate(&offset,&modulator);
        chorus.RequestDelayLineLength(baseDelay_ + depth_ + framesPerBuffer/sampleRate);
        chorus.SetRate(&timeVaryingRate);

        MonoToStereo monoToStereo(&chorus);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    return 0;
}
