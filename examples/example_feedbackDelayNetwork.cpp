
#include <vector>
#include <iostream>
#include <memory>

#include "Source.hpp"
#include "LookupTable.hpp"
#include "TabPlay.hpp"
#include "Delay.hpp"
#include "Mixer.hpp"
#include "Add.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "FeedbackDelayNetwork.hpp"
#include "GraphManager.hpp"


int main()
{
    {
        std::cout << "\n\tFeedbackDelayNetwork class\n" << std::endl;

        const double wetDryMix = 0.1;
        const std::vector<double> delayTimes = {0.029,0.037,0.057,0.0051};
        const double feedbackGain = 0.95;
        
        const double duration = 20, masterGain = 1;
        const int channels = 2;
        const size_t framesPerBuffer = 128;
        
        const std::string soundFile = "../soundFiles/rickets_75_mono.wav";

        const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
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
        const std::vector<std::vector<double>> feedbackMatrix =
        {
            { 0, c, c, 0},
            {-c, 0, 0,-c},
            { c, 0, 0,-c},
            { 0, c,-c, 0}
        };
        
        const std::vector<double> inputGains
        {1,1,1,1};
        const double FDNmasterGain = 1.; // 0.25
        const std::vector<double> delayMixdownGains = {1,1,1,1};

        LookupTable sample(soundFile, interpolation);
        const double sampleRate = sample.sampleRate();
        TabPlay looper(sample,true); //true for looping

        FeedbackDelayNetwork fdn(looper, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, FDNmasterGain, interpolation);

        MonoToStereo monoToStereo(fdn);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
}