
#include <iostream>
#include <memory>
#include <cassert>

#include "Source.hpp"
#include "LookupTable.hpp"
#include "TabPlay.hpp"
#include "MultiTapDelay.hpp"
#include "Mixer.hpp"
#include "Constant.hpp"
#include "LookupOscillator.hpp"
#include "VariableDelayTap.hpp"
#include "Add.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "Chorus.hpp"
#include "QuadChorus.hpp"
#include "VariableQuadChorus.hpp"
#include "GraphManager.hpp"

int main()
{
    const size_t wavetableSize = 16384;
    const int channels = 2, framesPerBuffer = 128;
    const double chorusGain = 0.95, masterGain = 0.95;

    const unsigned int playCount = 1;

    const double baseDelay = 0.010; //seconds
    const double depth = 0.001; //seconds
    assert(depth<=baseDelay);
    const double modulationFrequency = 2.0; //Hz

    const double wetDryMix = 0.5;
    // equal-power crossfade
    // const double dryGain = cos(wetDryMix * M_PI/2.);
    // const double wetGain = sin(wetDryMix * M_PI/2.);
    
    // Linear crossfade to match that of QuadChorus.
    // (VariableQuadChorus has equal-power crossfade.)
    // Since QC wet mix is constant, it's not so much an issue,
    // but perhaps it should be made equal-power like with QVC.
    const double wetGain = wetDryMix;
    const double dryGain = 1. - wetGain;
    
    const std::string soundFile("../soundFiles/rickets_75_mono.wav");
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    const bool antiAliasing = true;

    LookupTable sample(soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double duration = playCount * sample.size() / sampleRate;
    TabPlay looper(sample,true); //true for looping

    {
        std::cout << "\n\tquad-chorus assembled from Sources (no Choruses used)\n" << std::endl;

        Mixer mixer(chorusGain);
        mixer.AddSource(looper, dryGain); // add input signal to mixer

        MultiTapDelay multiTapDelay(looper, interpolation);
        multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay + depth);
        
        // create the variable taps

        Constant constantBaseDelay(baseDelay);

        // the four waveforms (of the apocalypse)
        std::vector<WaveShape> waveforms
        {
            WaveShape::SINE,
            WaveShape::COSINE,
            WaveShape::INVERTED_SINE,
            WaveShape::INVERTED_COSINE
        };

        std::vector<LookupTable> lookupTables(waveforms.size(), {wavetableSize,interpolation});

        // adding elements to list (unlike vector) will never invalidate iterators
        std::list<LookupOscillator> modulators;
        std::list<Add> tapTimes;
        std::list<VariableDelayTap> variableDelayTaps;

        for(size_t i = 0; i<waveforms.size(); ++i)
        {
            GenerateWavetable(waveforms[i],lookupTables[i]);
            modulators.emplace_back(depth, modulationFrequency, lookupTables[i]);
            tapTimes.emplace_back(constantBaseDelay, modulators.back());
            variableDelayTaps.emplace_back(multiTapDelay,tapTimes.back());
        }

        // add taps to mixer
        const double tapGain = wetGain / variableDelayTaps.size();
        for( auto & eachTap : variableDelayTaps) mixer.AddSource(eachTap, tapGain);

        MonoToStereo monoToStereo(mixer);
        GraphManager graphManager(monoToStereo); graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio; audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    {
        std::cout << "\n\tquad-chorus with class Chorus\n" << std::endl;

        Chorus chorus(chorusGain, looper, wavetableSize, interpolation);
        
        //gain, baseDelay(s), depth(s), frequency
        chorus.CreateNewTap(dryGain, 0, 0, 0);  //dry tap
        
        const std::vector<WaveShape> waveforms
        {
            WaveShape::SINE,
            WaveShape::INVERTED_SINE,
            WaveShape::COSINE,
            WaveShape::INVERTED_COSINE
        };
        const double tapGain = wetGain/waveforms.size(); //assuming 50/50 wet/dry

        std::vector<LookupTable> wavetables(waveforms.size(), {wavetableSize,interpolation});

        for(size_t i = 0; i<waveforms.size(); ++i)
        {
            GenerateWavetable(waveforms[i], wavetables[i]);
            chorus.CreateNewTapWithWaveform(tapGain, baseDelay, depth, modulationFrequency, wavetables[i]);
        }

        MonoToStereo monoToStereo(chorus); // upmix to stereo
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    {
        std::cout << "\n\tQuadChorus class\n" << std::endl;
        
        QuadChorus quadChorus(looper, chorusGain, baseDelay, depth, modulationFrequency, wetDryMix,
                              wavetableSize, interpolation);

        MonoToStereo monoToStereo(quadChorus);

        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    {
        std::cout << "\n\tVariableQuadChorus class with modulated chorus frequency\n" << std::endl;

        const double duration = 10; //seconds
        const double rateMin = 0.1, rateMax = 12;
        
        // constant chorus parameter streams
        Constant constantChorusGain(chorusGain);
        Constant constantWetDryMix(wetDryMix);
        Constant constantBaseDelay(baseDelay);
        Constant constantDepth(depth);

        const double maxBaseDelay = constantBaseDelay.value();
        const double maxDepth = constantDepth.value();
        const double maxRate = rateMax;

        // time-varying modulation frequency
        LookupTable invertedCosine(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::INVERTED_COSINE,invertedCosine);
        const double modulatorRate = 1./duration;

        LookupOscillator modulator((rateMax - rateMin)/2., modulatorRate, invertedCosine);
        Constant offset((rateMax-rateMin)/2. + rateMin);
        Add timeVaryingRate(offset,modulator);

        VariableQuadChorus chorus(looper, constantBaseDelay, constantDepth, timeVaryingRate, constantWetDryMix, constantChorusGain, wavetableSize, maxBaseDelay, maxDepth, maxRate, interpolation, antiAliasing);

        MonoToStereo monoToStereo(chorus);

        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    return 0;
}
