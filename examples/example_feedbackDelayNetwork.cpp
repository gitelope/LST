
#include <vector>
#include <iostream>
#include <memory>

#include "Source.hpp"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Delay.h"
#include "Mixer.h"
#include "Add.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "FeedbackDelayNetwork.hpp"
#include "GraphManager.hpp"


int main()
{
    std::cout << "\n\tfeedback delay network built from Sources\n" << std::endl;

    {
        // feedback delay network from components
        const std::vector<double> feedbackGains = {-0.95,0.95,0.95,-0.95};
        const std::vector<double> delayTimes = {0.029,0.037,0.057,0.0051};
        
        const double masterGain = 1;
        const double duration = 20; //seconds
        
        const int sampleRate = 44100;
        const int channels = 2;
        const size_t framesPerBuffer = 128;
        
        SampleTable sample("../soundFiles/rickets_75_mono.wav");
        TabPlay looper(&sample,true); //true for looping
        
        //construct delays
        auto delays = std::vector<Delay>();
        for(auto const & eachDelayTime : delayTimes)
        {
            delays.emplace_back(eachDelayTime);
        }
        //create output Mixer
        Mixer outputMixer(1./delays.size());
        
        //connect delays to output Mixer
        for(auto & eachDelay : delays)
        {
            outputMixer.AddSource(&eachDelay, 1.);
        }

        //create the feedback Mixers. (will function as matrix Mixer.)
        auto feedbackMixers = std::vector<Mixer>();
        for(std::size_t i=0; i<feedbackGains.size(); i++)
        {
            feedbackMixers.emplace_back(feedbackGains[i]);
        }
        
        //connect delays to feedback mixers
        for(auto & eachMixer : feedbackMixers)
        {
            for(auto & eachDelay : delays)
            {
                eachMixer.AddSource(&eachDelay, 1./delays.size());
            }
        }
        
        //create Adders
        auto adders = std::vector<Add>();
        for(auto & eachFeedbackMixer : feedbackMixers)
        {
            adders.emplace_back(&looper,&eachFeedbackMixer);
        }
        
        //register adders as inputs to the Delays
        for(size_t i=0; i<delays.size(); i++)
        {
            delays[i].SetInput(&adders[i]);
        }

        MonoToStereo monoToStereo(&outputMixer);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    {
        std::cout << "\n\tFeedbackDelayNetwork class\n" << std::endl;
        // might be worth making this sound identicallly to (previous)
        // example of FDN built from Sources.
        const double wetDryMix = 0.3;
        const std::vector<double> delayTimes = {0.029,0.037,0.057,0.0051};
        const double feedbackGain = 0.95;
        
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
        const double c = 1./sqrt(2.);
        std::vector<std::vector<double>> feedbackMatrix =
        {
            { 0, c, c, 0},
            {-c, 0, 0,-c},
            { c, 0, 0,-c},
            { 0, c,-c, 0}
        };
        
        const double duration = 20, masterGain = 1;
        const int sampleRate = 44100, channels = 2;
        const size_t framesPerBuffer = 128;

        SampleTable sample("../soundFiles/rickets_75_mono.wav");
        TabPlay looper(&sample,true); //true for looping
        FeedbackDelayNetwork fdn(delayTimes, feedbackGain, feedbackMatrix, wetDryMix, &looper);

        MonoToStereo monoToStereo(&fdn);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
}