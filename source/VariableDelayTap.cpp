
#include "VariableDelayTap.h"
#include <iostream>
#include <cassert>

VariableDelayTap::VariableDelayTap(SharedMultiTapDelay & multitap, SharedSource & tapTime)
:multiTapDelay(multitap),
alreadyVisited(false),
prepared(false),
tapTime(tapTime),
sampleRate(0)
{}
std::vector<double> const & VariableDelayTap::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(multiTapDelay!=nullptr);
        assert(tapTime!=nullptr);
        assert(buffer.size()!=0);
        multiTapDelay->out(tapTime,sampleRate,buffer,time);
    }
    return buffer;
}
void VariableDelayTap::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        multiTapDelay->ResetVisitedStatus();
        tapTime->ResetVisitedStatus();
    }
}
void VariableDelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
        tapTime->PrepareToPlay(sampleRate,framesPerBuffer);
    }
}
