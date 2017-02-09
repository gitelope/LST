
#include <vector>
#include <iostream>
#include <memory>

#include "Source.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Delay.h"
#include "Mixer.h"
#include "Add.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "FeedbackDelayNetwork.hpp"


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
        
        auto sample =
        std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        SharedSource looper
        = std::make_shared<TabPlay>(sample,true); //true for looping
        
        //construct delays
        auto delays = std::vector<SharedDelay>();
        for(auto const & eachDelayTime : delayTimes)
        {
            delays.push_back(std::make_shared<Delay>(eachDelayTime));
        }
        
        //create output Mixer
        auto outputMixer = std::make_shared<Mixer>(1./delays.size());
        
        //connect delays to output Mixer
        for(auto & eachDelay : delays)
        {
            auto delayUpcast = SharedSource(eachDelay);
            outputMixer->AddSource(delayUpcast, 1.);
        }
        
        //create the feedback Mixers. (will function as matrix Mixer.)
        auto feedbackMixers = std::vector<SharedMixer>();
        for(std::size_t i=0; i<feedbackGains.size(); i++)
        {
            feedbackMixers.push_back(std::make_shared<Mixer>(feedbackGains[i]));
        }
        
        //connect delays to feedback mixers
        for(auto & eachMixer : feedbackMixers)
        {
            for(auto & eachDelay : delays)
            {
                auto delayUpcast = SharedSource(eachDelay);
                eachMixer->AddSource(delayUpcast, 1./delays.size());
            }
        }
        
        //create Adders
        auto adders = std::vector<SharedAdd>();
        for(auto & eachFeedbackMixer : feedbackMixers)
        {
            auto mixerUpcast = SharedSource(eachFeedbackMixer);
            adders.push_back(std::make_shared<Add>(looper,mixerUpcast));
        }
        
        //register adders as inputs to the Delays
        for(size_t i=0; i<delays.size(); i++)
        {
            auto adderUpcast = SharedSource(adders.at(i));
            delays.at(i)->SetInput(adderUpcast);
        }
        
        auto mixerUpcast = SharedSource(outputMixer);
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerUpcast);
        
        monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
        
        Audio audio;
        audio.Initialize(channels);
        audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
        audio.RunStreamForDuration(duration);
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
        
        //https://ccrma.stanford.edu/~jos/pasp/History_FDNs_Artificial_Reverberation.html
        const double c = 1./sqrt(2.);
        std::vector<std::vector<double>> feedbackMatrix =
        {
            { 0, c, c, 0},
            {-c, 0, 0,-c},
            { c, 0, 0,-c},
            { 0, c,-c, 0}
        };
        
        const double masterGain = 1;
        const double duration = 20; //seconds
        
        const int sampleRate = 44100;
        const int channels = 2;
        const size_t framesPerBuffer = 128;
        
        auto sample =
        std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        SharedSource looper
        = std::make_shared<TabPlay>(sample,true); //true for looping
        
        auto fdn
        = std::make_shared<FeedbackDelayNetwork>(delayTimes, feedbackGain, feedbackMatrix, wetDryMix, looper);
        
        auto fdnUpcast = SharedSource(fdn);
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(fdnUpcast);
        
        monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
        
        Audio audio;
        audio.Initialize(channels);
        audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
        audio.RunStreamForDuration(duration);
    }
}