
#include "VariableDelayTap.h"
#include <iostream>
#include <cassert>

VariableDelayTap::VariableDelayTap(std::shared_ptr<MultiTapDelay> & multitap, SharedSource & tapTime)
:multiTapDelay(multitap),
alreadyVisited(false),
tapTime(tapTime),
sampleRate(0)
{}
std::vector<double> const & VariableDelayTap::out(){
    if(!alreadyVisited){
        assert(multiTapDelay!=nullptr);
        assert(tapTime!=nullptr);
        assert(buffer.size()!=0);
        multiTapDelay->out(tapTime,sampleRate,buffer);
        alreadyVisited = true;
    }
    return buffer;
}
void VariableDelayTap::ResetVisitedStatus(){
    if(alreadyVisited){
        multiTapDelay->ResetVisitedStatus();
        tapTime->ResetVisitedStatus();
        alreadyVisited = false;
    }
}
void VariableDelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
    tapTime->PrepareToPlay(sampleRate,framesPerBuffer);
}
