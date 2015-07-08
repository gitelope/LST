
#include "FeedbackDelayNetwork.h"
#include "Source.h"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork()
:alreadyVisited(false),
masterGain(1),
sampleRate(0)
{
    //construct FDN
}
void FeedbackDelayNetwork::ResisterInput(SharedSource & input){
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
