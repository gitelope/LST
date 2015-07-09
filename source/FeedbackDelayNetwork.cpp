
#include "FeedbackDelayNetwork.h"
#include "Source.h"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix, double wetDryMix, SharedSource & input)
:wetMix(std::make_shared<Mixer>(1./delayTimes.size())),
outputMix(std::make_shared<Mixer>(1.)),
soundSource(input),
alreadyVisited(false),
prepared(false),
masterGain(1),
sampleRate(0),
feedbackGain(feedbackGain)
{
    const std::size_t n = delayTimes.size();
    assert(feedbackMatrix.size() == n);
    assert(feedbackMatrix[0].size() == n);

    //create Delays
    for(auto eachDelayTime : delayTimes){
        delays.push_back(std::make_shared<Delay>(eachDelayTime));
    }

    //connect Delays to output Mixer
    for(auto eachDelay : delays){
        auto delayUpcast = SharedSource(eachDelay);
        wetMix->AddSource(delayUpcast,1.);
    }

    //create feedback Mixers and connect Delays
    for(auto const & eachRow : feedbackMatrix){
        auto mixer = std::make_shared<Mixer>(feedbackGain);
        std::size_t i = 0;
        for(auto const & gain : eachRow){
            auto delayUpcast = SharedSource(delays[i++]);
            mixer->AddSource(delayUpcast, gain);
        }
        feedbackMixers.push_back(mixer);
    }

    //create adders
    for(auto & eachFeedbackMixer : feedbackMixers){
        auto mixerUpcast = SharedSource(eachFeedbackMixer);
        adders.push_back(std::make_shared<Sum>(soundSource,mixerUpcast));
    }

    //register adders as inputs to the Delays
    size_t i = 0;
    for(auto eachDelay :  delays){
        auto adderUpcast = SharedSource(adders[i++]);
        eachDelay->SetInput(adderUpcast);
    }

    //wet/dry mix
    outputMix->AddSource(soundSource, 1. - wetDryMix);
    auto wetMixUpcast = SharedSource(wetMix);
    outputMix->AddSource(wetMixUpcast, wetDryMix);
}
void FeedbackDelayNetwork::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        outputMix->ResetVisitedStatus();
    }
}
std::vector<double> const & FeedbackDelayNetwork::out(){
    assert(soundSource != nullptr);
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        output = outputMix->out();
    }
    return output;
}
void FeedbackDelayNetwork::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != output.size()){
        this->sampleRate = sampleRate;
        output.resize(framesPerBuffer);
        alreadyVisited=false;
        prepared = true;
        outputMix->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void FeedbackDelayNetwork::SetFeedback(double gain){
    assert(0 <= gain); assert(gain <= 1);
    feedbackGain = gain;
    for(auto & eachMixer : feedbackMixers){
        eachMixer->SetMasterGain(feedbackGain);
    }
    //set master gain of all feedback mixers to this value
}
/*
 void FeedbackDelayNetwork::RegisterInput(SharedSource & input){
 assert( input != nullptr);
 soundSource = input;
 }
*/