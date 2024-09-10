
#include <vector>
#include <iostream>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/FeedbackDelayNetwork.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    Print ("FeedbackDelayNetwork");

    const double wetDryMix = 0.15;
    const lst::Buffer delayTimes {0.029,0.037,0.057,0.0051};
    const double feedbackGain = 0.70;

    const double duration = 20, masterGain = 1;
    const int channels = 2;
    const int framesPerBuffer = 128;

    const std::string soundFile = "../soundFiles/rickets_75_mono.wav";

    const auto interpolation = InterpolationStrategy::hermite;
    /*
     const double c = 1./delayTimes.size();
     std::vector<std::vector<double>> feedbackMatrix =
     {
     {c, c, c},
     {c, c, c},
     {c, c, c}
     };
     */

    /*
     // a Hadamard matrix (H4)
     const double h = 0.5;
     std::vector<std::vector<double>> feedbackMatrix =
     {
     {h, h, h, h},
     {h,-h, h,-h},
     {h, h,-h,-h},
     {h,-h,-h, h}
     };
     */

    // https://ccrma.stanford.edu/~jos/pasp/History_FDNs_Artificial_Reverberation.html
    const double c = 1./sqrt(2.) * feedbackGain;
    const std::vector<std::vector<double>> feedbackMatrix
    {
        { 0, c, c, 0},
        {-c, 0, 0,-c},
        { c, 0, 0,-c},
        { 0, c,-c, 0}
    };

    const lst::Buffer inputGains {1,1,1,1};
    const double FDNmasterGain = 1.; // 0.25
    const lst::Buffer delayMixdownGains = {1,1,1,1};

    const auto sample = readFromDisk (soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    TabPlay looper {sample, true}; //true for looping

    FeedbackDelayNetwork fdn {looper, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, FDNmasterGain, interpolation};
    MonoToStereo stereoUpmix {fdn};
    GraphManager graphManager {stereoUpmix};

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    AudioPlayer ap {channels, sampleRate, framesPerBuffer};
    ap.Play (graphManager, masterGain, duration);
}
