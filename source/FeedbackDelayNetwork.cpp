
#include "FeedbackDelayNetwork.h"
#include "Source.h"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix)
:alreadyVisited(false),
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
}
void FeedbackDelayNetwork::RegisterInput(SharedSource & input){
    assert( input != nullptr);
    soundSource = input;
}
void FeedbackDelayNetwork::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        outputMixer->ResetVisitedStatus();
    }
}
std::vector<double> const & FeedbackDelayNetwork::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        output = outputMixer->out();
    }
    return output;
}
void FeedbackDelayNetwork::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != output.size()){
        this->sampleRate = sampleRate;
        output.resize(framesPerBuffer);
        alreadyVisited=false;
        prepared = true;
        outputMixer->PrepareToPlay(sampleRate, framesPerBuffer);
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