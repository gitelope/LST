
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

    ////////////////////////////////////////////////////////
    const double wetDryMix = 0.8;
    const lst::Buffer delayTimes {0.029,0.037,0.057,0.0051};
    const double feedbackGain = 0.90;

    const Buffer inputGains {1,1,1,1};
    const double FDN_masterGain = 1.;
    const Buffer delayMixdownGains {1,1,1,1};

    /*
     const double c = 1./delayTimes.size();
     std::vector<Buffer> feedbackMatrix
     {
     {c, c, c},
     {c, c, c},
     {c, c, c}
     };

     // a Hadamard matrix (H4)
     const double h = 0.5;
     std::vector<Buffer> feedbackMatrix
     {
     {h, h, h, h},
     {h,-h, h,-h},
     {h, h,-h,-h},
     {h,-h,-h, h}
     };
     */

    // https://ccrma.stanford.edu/~jos/pasp/History_FDNs_Artificial_Reverberation.html
    const double c = 1./sqrt(2.) * feedbackGain;
    const std::vector<Buffer> feedbackMatrix
    {
        { 0, c, c, 0},
        {-c, 0, 0,-c},
        { c, 0, 0,-c},
        { 0, c,-c, 0}
    };

    const std::string soundFile = "../soundFiles/C4.wav";

    const double masterGain = 1;
    ////////////////////////////////////////////////////////

    auto interpolation = InterpolationStrategy::hermite;

    const int channels = 2, framesPerBuffer = 128;

    // input
    const auto sample = readFromDisk (soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double duration = sample.size() / sampleRate;
    TabPlay looper {sample, true}; //true for looping

    FeedbackDelayNetwork fdn {looper, inputGains, delayTimes,
        feedbackMatrix, delayMixdownGains, wetDryMix, FDN_masterGain, interpolation};

    MonoToStereo stereoUpmix {fdn};
    GraphManager graphManager {stereoUpmix};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    AudioPlayer ap {channels, sampleRate, framesPerBuffer};
    ap.Play (graphManager, masterGain, duration);
}
