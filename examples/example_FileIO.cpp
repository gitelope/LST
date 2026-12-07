// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/file/Record.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/constants.hpp>
#include <LST/math/Cosine.hpp>
#include <LST/math/Gain.hpp>
#include <LST/math/Multiply.hpp>
#include <LST/math/Sine.hpp>
#include <LST/math/WhiteNoise.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/multichannel/SampleInterleaver.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

#include <chrono>
#include <filesystem>
#include <thread>

using namespace std::chrono_literals;
using namespace lst;

int main ()
{

    // 1) Audition white noise with tremolo and dynamic panning.
    // 2) Record to disk.
    // 3) Read in as stereo using FileReader and play back.

    {
        const std::filesystem::path filepath {"./ping-pong.wav"};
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
            constexpr double pi_over_2 = pi / 2.;
            Gain panPhase (pi_over_2, pan);
            Cosine L_gain (panPhase);
            Sine   R_gain (panPhase);
            Multiply L (L_gain, tremoloOut);
            Multiply R (R_gain, tremoloOut);

            SampleInterleaver root (1., L, R);
            GraphManager graphManager (root);

            constexpr double duration = panningCycles * pannerPeriod;
            {
                Print ("Audio playback - white noise with tremolo and equal-power, ping-pong panning");

                graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
                Play (graphManager, playbackGain, duration, channels);
            }
            {
                Print ("Record() - render stereo audio, normalize, save to disk");

                // render parameters
                const int concurrentRenderProcesses = 1; // raise to speed up rendering with concurrency
                constexpr bool normalizeRecording = true;

                graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

                // lst::Record is a convenience function that uses lst::WriteWAV
                Record (graphManager,
                        playbackGain, normalizeRecording,
                        duration, channels,
                        concurrentRenderProcesses,
                        FileFormat::WAV,
                        FileEncoding::FloatPCM_32,
                        filepath);
            }
        }
        std::this_thread::sleep_for (500ms);
        {
            Print ("FileReader - stereo file read into L and R tables, then played back");

            const auto [L,R] = readStereo (filepath, InterpolationStrategy::linear);
            // interpolation strategy is an arbitrary choice since there will be no interpolation

            TabPlay left  (L, false);
            TabPlay right (R, false);

            SampleInterleaver root (1., {&left, &right});

            GraphManager graphManager (root);

            const auto sampleRate {static_cast<double> (L.sampleRate())};
            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

            const auto frames {L.size()};
            const double duration = frames / sampleRate;
            Play (graphManager, playbackGain, duration, channels);
        }
    }
}
