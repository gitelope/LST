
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

    std::string soundFile("../soundFiles/noise_pulse_one_second_mono.wav");
    auto beat = readFromDisk (soundFile, InterpolationStrategy::hermite);
    const double sampleRate = beat.sampleRate();
    const double duration = 4 * beat.size() / sampleRate;
    TabPlay noisePulse (beat, true /*looping*/);


    ////////////////////////////////////////////////////////
    const double wetDryMix = 0.2;
    const lst::Buffer delayTimes {0.029,0.037,0.057,0.0051};
    const double feedbackGain = 0.90;

    const Buffer inputGains {1,1,1,1};
    const double FDN_masterGain = 1.;
    const Buffer delayMixdownGains {1,1,1,1};

    // https://ccrma.stanford.edu/~jos/pasp/History_FDNs_Artificial_Reverberation.html
    const double c = 1./sqrt(2.) * feedbackGain;
    const std::vector<Buffer> feedbackMatrix
    {
        { 0, c, c, 0},
        {-c, 0, 0,-c},
        { c, 0, 0,-c},
        { 0, c,-c, 0}
    };

    const double masterGain = 1;
    ////////////////////////////////////////////////////////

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

    auto interpolation = InterpolationStrategy::hermite;

    const int channels = 2, framesPerBuffer = 128;

    FeedbackDelayNetwork fdn {noisePulse, inputGains, delayTimes,
        feedbackMatrix, delayMixdownGains, wetDryMix, FDN_masterGain, interpolation};

    MonoToStereo stereoUpmix {fdn};
    GraphManager graphManager {stereoUpmix};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    AudioPlayer ap {channels, sampleRate, framesPerBuffer};
    ap.Play (graphManager, masterGain, duration);
}
