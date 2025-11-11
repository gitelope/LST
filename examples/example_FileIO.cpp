
#include <iostream>
#include <io/FileRead.hpp>
#include <io/FileWrite.hpp>
#include <math/WhiteNoise.hpp>
#include <math/Gain.hpp>
#include <math/Sine.hpp>
#include <math/Cosine.hpp>
#include <math/Multiply.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table_lookup/LookupOscillator.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include <multichannel/SampleInterleaver.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/PlayAndRecord.hpp>
#include "helper_functions.hpp"

#include <numbers>
#include <chrono>
#include <thread>

using namespace lst;
using namespace std::chrono_literals;

int main ()
{

    // 1) Audition white noise with tremolo and dynamic panning.
    // 2) Record to disk.
    // 3) Read in as stereo using FileReader and play back.
    // 4) Read in as mono using FileReader and play back.
    // 5) Read in as mono using readFromDisk() (more convenient) and play back.

    {
        constexpr auto filePath = "./ping-pong.wav";
        constexpr int framesPerBuffer = 128;
        constexpr int channels = 2; // stereo for both playback and output file
        constexpr double playbackGain = 1.;

        {
            /////////////////////////////////////////
            // FX parameters:
            //
            // TREMOLO
            constexpr double tremoloFrequency = 5;
            // depth should be in the range [0,1].
            // 0 is no tremolo and 1 is full tremolo.
            constexpr double tremoloDepth = 1.;
            //
            // PING-PONG PANNING
            constexpr int beatsPerCycle = 16;
            constexpr double panningCycles = 2;
            /////////////////////////////////////////

            constexpr int sampleRate = 96000;

            WhiteNoise noise;

            // tremolo
            LookupTable sineTable (8192, InterpolationStrategy::hermite);
            GenerateSineTable (sineTable, 1. - tremoloDepth, 1.);
            LookupOscillator envelope (1., tremoloFrequency, sineTable);
            Multiply tremoloOut (noise, envelope);

            // ping-pong panning (equal-power)
            constexpr double pannerPeriod = beatsPerCycle / tremoloFrequency;
            // will pan from left to right and back to left
            LookupTable panningTable ({0, 1} /* triangular waveform*/, InterpolationStrategy::linear);
            constexpr double pannerFrequency = 1/pannerPeriod;
            LookupOscillator pan (1., pannerFrequency, panningTable);
            constexpr double pi_over_4 = std::numbers::pi / 2.;
            Gain panPhase (pi_over_4, pan);
            Cosine L_gain (panPhase);
            Sine   R_gain (panPhase);
            Multiply L (L_gain, tremoloOut);
            Multiply R (R_gain, tremoloOut);

            SampleInterleaver root (1., L, R);
            GraphManager graphManager (root);

            constexpr double duration = panningCycles * pannerPeriod;
            {
                Print("Audio playback - white noise with tremolo and equal-power, ping-pong panning");

                graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
                Play (graphManager, playbackGain, duration, channels);
            }
            {
                Print("Record() - render stereo audio, normalize, save to disk");

                // render parameters
                const int concurrentRenderProcesses = 1; // raise to speed up rendering with concurrency
                constexpr bool normalizeRecording = true;

                graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
                Record (graphManager,
                        playbackGain, normalizeRecording,
                        duration, channels,
                        concurrentRenderProcesses,
                        FileEncoding::WAV_FloatPCM_32,
                        filePath);
            }
        }
        std::this_thread::sleep_for(1000ms);
        {
            Print ("FileReader - stereo file read into L and R tables, then played back");

            FileReader fileReader (filePath);

            const double sampleRate {static_cast<double> (fileReader.sampleRate())};
            const auto frames {fileReader.frames()};

            const double duration = frames / sampleRate;

            const LookupTable L = fileReader.getChannel (0, InterpolationStrategy::hermite);
            const LookupTable R = fileReader.getChannel (1, InterpolationStrategy::hermite);

            TabPlay left  (L, false);
            TabPlay right (R, false);

            SampleInterleaver root (1., {&left, &right});

            GraphManager graphManager (root);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, playbackGain, duration, channels);
        }
        std::this_thread::sleep_for(1000ms);
        {
            Print ("FileReader - stereo file read into mono table, then played back");

            FileReader fileReader (filePath);

            const double sampleRate {static_cast<double> (fileReader.sampleRate())};
            const auto frames {fileReader.frames()};

            const double duration = frames / sampleRate;

            const LookupTable monoTable = fileReader.getMono (InterpolationStrategy::hermite);

            TabPlay mono (monoTable, false);

            MonoToStereo root (mono);

            GraphManager graphManager (root);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, playbackGain, duration, channels);
        }
        std::this_thread::sleep_for(1000ms);
        {
            Print ("readFromDisk() - stereo file read into mono table (more convenient than FileReader)");

            LookupTable table = readFromDisk (filePath, InterpolationStrategy::hermite);
            const double sampleRate = table.sampleRate();

            const double duration = table.size() / sampleRate;

            TabPlay mono (table, false);

            MonoToStereo root (mono);

            GraphManager graphManager (root);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, playbackGain, duration, channels);
        }
    }
}
