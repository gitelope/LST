
#include <iostream>
#include <vector>
#include <list>
#include <cassert>
#include <sampling/LookupTable.hpp>
#include <sampling/FileIO.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/MultiTapDelay.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Add.hpp>
#include <math/Constant.hpp>
#include <delay/VariableDelayTap.hpp>
#include <delay/Chorus.hpp>
#include <delay/VariableChorus.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

int main()
{
    const size_t framesPerBuffer = 128, wavetableSize = 16384;
    const int channels = 2;
    const double masterGain = 0.95;
    const lst::InterpolationStrategy interpolation = lst::InterpolationStrategy::hermite;
    const bool antiAliasing = true;

    // input loop
    const std::string soundFile("../soundFiles/rickets_75_mono.wav");
    const int repetitions = 1;
    auto sample = lst::readFromDisk (soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double duration = repetitions * sample.size() / sampleRate; // int * size_t / double
    lst::TabPlay looper(sample,true); //true for looping

    {
        // chorus parameters
        const std::vector<double> baseDelay {0.05, 0.03}; // seconds
        const std::vector<double> depth {0.0002, 0.0002}; // seconds
        const std::vector<double> modulationFrequency {4.9,       7.5};
        const double dryGain = 0.75, tapGain = 0.25/baseDelay.size();

        {
            std::cout << "\n\tdry input loop for comparison\n" << std::endl;

            lst::MonoToStereo stereoUpmix(looper);
            lst::GraphManager graphManager(stereoUpmix);
            
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
            audio.Play(graphManager, masterGain, duration);
        }
        {
            std::cout << "\n\tchorus applied via class Chorus\n" << std::endl;

            lst::Chorus chorus(looper, dryGain, wavetableSize, interpolation);

            for(size_t i = 0; i < baseDelay.size(); ++i)
                chorus.CreateNewTap(tapGain, baseDelay[i], depth[i], modulationFrequency[i]);

            lst::MonoToStereo stereoUpmix(chorus);
            lst::GraphManager graphManager(stereoUpmix);

            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
            audio.Play(graphManager, masterGain, duration);
        }
        {
            std::cout << "\n\tidentical chorus effect assembled from Sources\n" << std::endl;

            lst::MultiTapDelay multiTapDelay(looper, interpolation);
            
            lst::Mixer mixer(1.);
            
            lst::LookupTable sineTable(wavetableSize, interpolation);
            GenerateWavetable(lst::WaveShape::SINE,sineTable);
            
            std::list<lst::LookupOscillator> tapModulators;
            std::list<lst::Constant> baseTapLengthInSeconds;
            std::list<lst::Add> tapTimeInSeconds;
            std::list<lst::VariableDelayTap> taps;
            
            // create the variable delay taps
            for(size_t i=0; i < baseDelay.size(); ++i)
            {
                multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay[i] + depth[i]);
                assert(depth[i]<=baseDelay[i]);
                tapModulators.emplace_back(depth[i], modulationFrequency[i], sineTable);
                baseTapLengthInSeconds.emplace_back(baseDelay[i]);
                tapTimeInSeconds.emplace_back(baseTapLengthInSeconds.back(), tapModulators.back());
                taps.emplace_back(multiTapDelay, tapTimeInSeconds.back());
                mixer.AddSource(taps.back(),tapGain);
            }
            mixer.AddSource(looper,dryGain); // dry signal

            lst::MonoToStereo stereoUpmix(mixer);
            lst::GraphManager graphManager(stereoUpmix);

            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
            audio.Play(graphManager, masterGain, duration);
        }
    }
    {
        std::cout << "\n\tclass VariableChorus\n\t(parameters controlled by Source input streams)\n\tIn this example, the rate is varied over time.\n\tIt goes up and then back down.\n" << std::endl;

        const double duration = 12;

        // chorus settings
        const double baseDelay = 0.005;
        lst::Constant constantBaseDelay(baseDelay);
        lst::Constant constantDepth(baseDelay); // 100% depth
        const double rateMin = 0, rateMax = 12; //7;
        // 1 cycle of modulation over the duration
        const double modulatorRate = 1./duration;
        lst::Constant constantDryGain(0.5);
        lst::Constant constantTapGain(0.5);
        lst::Constant constantChorusOutputGain(0.85);

		// VariableChorus(Source & input, Source & dryGain, Source & masterGain, size_t defaultWavetableSize, InterpolationStrategy defaultSineTableInterpolation, InterpolationStrategy inputHistoryInterpolation, bool antialiasing);
        lst::VariableChorus variableChorus(looper, constantDryGain, constantChorusOutputGain, wavetableSize, interpolation, interpolation, antiAliasing);
        
        // adding a single variable tap
        lst::LookupTable invertedCosineTable(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::INVERTED_COSINE,invertedCosineTable);
        lst::LookupOscillator modulator((rateMax - rateMin)/2., modulatorRate, invertedCosineTable);
        lst::Constant offset((rateMax-rateMin)/2. + rateMin);
        lst::Add timeVaryingRate(offset,modulator);

        const double maxBaseDelay = constantBaseDelay.value();
        const double maxDepth = constantDepth.value();
        const double maxRate = rateMax;

        variableChorus.CreateNewTap(constantTapGain, constantBaseDelay, constantDepth, timeVaryingRate, maxBaseDelay, maxDepth, maxRate);

        lst::MonoToStereo stereoUpmix(variableChorus);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    return 0;
}
