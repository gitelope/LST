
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
#include <io/AudioPlayer.hpp>
#include "helper_functions.hpp"

#include <numbers>

using namespace lst;

int main ()
{
    {
        const auto filePath = "./ping-pong.wav";
        const int framesPerBuffer {128};
        const int channels {2}; // stereo for both playback and output file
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
            constexpr double pannerPeriod {8};
            constexpr double panningCycles {1};
            /////////////////////////////////////////

            constexpr int sampleRate {96000};
            const int concurrentRenderProcesses {1}; // raise to speed up rendering
            const int outputFileChannels {2};

            WhiteNoise noise;

            // tremolo
            LookupTable cosineTable {8192, InterpolationStrategy::hermite};
            GenerateCosineTable (cosineTable, 1. - tremoloDepth, 1.);
            LookupOscillator envelope {1., tremoloFrequency, cosineTable};
            Multiply tremoloOut {noise, envelope};

            // ping-pong panning (equal-power)
            const double duration {panningCycles * pannerPeriod};
            LookupTable panningTable {{0, 1} /* triangular waveform*/, InterpolationStrategy::linear};
            const double pannerFrequency {1/pannerPeriod};
            LookupOscillator pan {1., pannerFrequency, panningTable};
            constexpr double pi_over_4 {std::numbers::pi / 2.};
            Gain panPhase {pi_over_4, pan};
            Cosine L_gain {panPhase};
            Sine   R_gain {panPhase};
            Multiply L {L_gain, tremoloOut};
            Multiply R {R_gain, tremoloOut};

            SampleInterleaver root {1., L, R};
            GraphManager graphManager {root};

            {
                Print("Audio playback - white noise with tremolo and equal-power, ping-pong panning");

                graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
                AudioPlayer player {channels, sampleRate, framesPerBuffer};
                player.Play (graphManager, 1., duration);
            }
            {
                Print("WriteToDisk() - render stereo audio, normalize, save to disk");

                graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
                const int lengthInFrames {static_cast<int> (duration * sampleRate)};

                Buffer rendered (lengthInFrames * outputFileChannels); // will be saved to file once rendering finishes

                int remainingFramesToRender {lengthInFrames};

                while (remainingFramesToRender)
                {
                    const int framesToRender = std::min (framesPerBuffer, remainingFramesToRender);
                    const int start {lengthInFrames - remainingFramesToRender};

                    Buffer const & out = graphManager.out (concurrentRenderProcesses, framesToRender);
                    for (int frame = start; frame < start + framesToRender; ++frame)
                    {
                        for (int channel = 0; channel < channels; ++channel)
                        {
                            rendered [frame * channels + channel] = out [(frame - start) * channels + channel];
                        }
                    }
                    remainingFramesToRender -= framesToRender;
                }
                Normalize (rendered);
                WriteToDisk (rendered, outputFileChannels, sampleRate, filePath);
            }
        }
        {
            Print ("FileReader - stereo file read into L and R tables, then played back");

            FileReader fileReader (filePath);

            const double sampleRate {static_cast<double> (fileReader.sampleRate())};
            const auto frames {fileReader.frames()};

            const double duration {frames / sampleRate};

            const LookupTable L = fileReader.getChannel (0, InterpolationStrategy::hermite);
            const LookupTable R = fileReader.getChannel (1, InterpolationStrategy::hermite);

            TabPlay left  {L, false};
            TabPlay right {R, false};

            SampleInterleaver root {1., {&left, &right}};

            GraphManager graphManager {root};
            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

            AudioPlayer player {channels, sampleRate, framesPerBuffer};
            player.Play (graphManager, 1., duration);
        }
        {
            Print ("FileReader - stereo file read into mono table, then played back");

            FileReader fileReader (filePath);

            const double sampleRate {static_cast<double> (fileReader.sampleRate())};
            const auto frames {fileReader.frames()};

            const double duration {frames / sampleRate};

            const LookupTable monoTable = fileReader.getMono (InterpolationStrategy::hermite);

            TabPlay mono {monoTable, false};

            MonoToStereo root (mono);

            GraphManager graphManager {root};
            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

            AudioPlayer player {channels, sampleRate, framesPerBuffer};
            player.Play (graphManager, 1., duration);
        }
        {
            Print ("readFromDisk() - stereo file is converted to mono, then played back");

            LookupTable table = readFromDisk (filePath, InterpolationStrategy::hermite);
            const double sampleRate {table.sampleRate()};

            const double duration {table.size() / sampleRate};

            TabPlay mono {table, false};

            MonoToStereo root {mono};

            GraphManager graphManager {root};
            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

            AudioPlayer player {channels, sampleRate, framesPerBuffer};
            player.Play (graphManager, 1., duration);
        }
    }
}
