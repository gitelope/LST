
#include <iostream>
#include <cassert>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/MultiTapDelay.hpp>
#include <math/Mixer.hpp>
#include <math/Constant.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <delay/VariableDelayTap.hpp>
#include <math/Add.hpp>
#include <delay/Chorus.hpp>
#include <delay/QuadChorus.hpp>
#include <delay/VariableQuadChorus.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>

int main()
{
    const size_t wavetableSize = 16384;
    const int channels = 2, framesPerBuffer = 128;
    const double masterGain = 0.95, chorusGain = 1;

    const unsigned int playCount = 2;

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
    const double wetGain = wetDryMix*chorusGain;
    const double dryGain = (1. - wetGain)*chorusGain;

    const std::string soundFile("../soundFiles/rickets_75_mono.wav");
    const auto interpolation = lst::InterpolationStrategy::hermite;
    const bool antiAliasing = true;

    auto sample = lst::readFromDisk (soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    lst::TabPlay looper(sample,true); //true for looping
    {
        std::cout << "\n\tquad-chorus assembled from Sources (no Choruses used)\n" << std::endl;
        const double duration = playCount * sample.size() / sampleRate;

        lst::Mixer mixer(1.);
        mixer.AddSource(looper, dryGain); // add input signal to mixer

        lst::MultiTapDelay multiTapDelay(looper, interpolation);
        multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay + depth);

        // create the variable taps

        lst::Constant constantBaseDelay(baseDelay);

        // the four waveforms (of the apocalypse)
        std::vector<lst::WaveShape> waveforms
        {
            lst::WaveShape::SINE,
            lst::WaveShape::COSINE,
            lst::WaveShape::INVERTED_SINE,
            lst::WaveShape::INVERTED_COSINE
        };

        std::vector<lst::LookupTable> lookupTables(waveforms.size(), {wavetableSize,interpolation});

        // adding elements to list (unlike vector) will never invalidate iterators
        std::list<lst::LookupOscillator> modulators;
        std::list<lst::Add> tapTimes;
        std::list<lst::VariableDelayTap> variableDelayTaps;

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

        lst::MonoToStereo stereoUpmix(mixer);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    {
        std::cout << "\n\tquad-chorus with class Chorus\n" << std::endl;
        const double duration = playCount * sample.size() / sampleRate;

        lst::Chorus chorus(looper, dryGain, wavetableSize, interpolation);

        const std::vector<lst::WaveShape> waveforms
        {
            lst::WaveShape::SINE,
            lst::WaveShape::INVERTED_SINE,
            lst::WaveShape::COSINE,
            lst::WaveShape::INVERTED_COSINE
        };
        const double tapGain = wetGain/waveforms.size(); //assuming 50/50 wet/dry

        std::vector<lst::LookupTable> wavetables(waveforms.size(), {wavetableSize,interpolation});

        for(size_t i = 0; i<waveforms.size(); ++i)
        {
            GenerateWavetable(waveforms[i], wavetables[i]);
            chorus.CreateNewTapWithWaveform(tapGain, baseDelay, depth, modulationFrequency, wavetables[i]);
        }

        lst::MonoToStereo stereoUpmix(chorus);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    {
        std::cout << "\n\tQuadChorus class\n" << std::endl;
        const double duration = playCount * sample.size() / sampleRate;

        lst::QuadChorus quadChorus(looper, chorusGain, baseDelay, depth, modulationFrequency, wetDryMix, wavetableSize, interpolation);
        lst::MonoToStereo stereoUpmix(quadChorus);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    {
        std::cout << "\n\tVariableQuadChorus class with modulated chorus frequency\n" << std::endl;

        const double duration = 10; //seconds
        const double rateMin = 0.1, rateMax = 12;

        // constant chorus parameter streams
        lst::Constant constantChorusGain(chorusGain);
        lst::Constant constantWetDryMix(wetDryMix);
        lst::Constant constantBaseDelay(baseDelay);
        lst::Constant constantDepth(depth);

        const double maxBaseDelay = constantBaseDelay.value();
        const double maxDepth = constantDepth.value();
        const double maxRate = rateMax;

        // time-varying modulation frequency
        lst::LookupTable invertedCosine(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::INVERTED_COSINE,invertedCosine);
        const double modulatorRate = 1./duration;

        lst::LookupOscillator modulator((rateMax - rateMin)/2., modulatorRate, invertedCosine);
        lst::Constant offset((rateMax-rateMin)/2. + rateMin);
        lst::Add timeVaryingRate(offset,modulator);

        /*
        VariableQuadChorus(Source & input,
                           Source & baseDelay,
                           Source & depth,
                           Source & frequency,
                           Source & wetDryMix,
                           Source & masterGain,
                           double maxBaseDelay,
                           double maxDepth,
                           double maxRate,
                           size_t wavetableSize,
                           InterpolationStrategy wavetableInterpolation,
                           InterpolationStrategy inputHistoryInterpolation,
                           bool antiAliasing);
         */
        lst::VariableQuadChorus variableQuadChorus(looper, constantBaseDelay, constantDepth, timeVaryingRate, constantWetDryMix, constantChorusGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, interpolation, interpolation, antiAliasing);
        lst::MonoToStereo stereoUpmix(variableQuadChorus);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    return 0;
}
