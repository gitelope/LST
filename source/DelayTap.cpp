
#include "DelayTap.h"
#include <iostream>
#include <cassert>

static const bool debugDelayTap = false;

DelayTap::DelayTap(SharedMultiTapDelay & multitap,
                   double tapTime)
:multiTapDelay(multitap),
alreadyVisited(false),
prepared(false),
tapTime(tapTime),
sampleRate(0)
{
    assert(multitap!=nullptr);
}

double DelayTap::tapTimeInSamples() const{
    return tapTime*sampleRate;
}
std::vector<double> const & DelayTap::out( unsigned long long int time ){
    if(debugDelayTap){
        std::cout << "DelayTap::out()" << std::endl;
    }
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        if(debugDelayTap){
            std::cout << "tap time (in sample): " << tapTimeInSamples() << std::endl;
            std::cout << "DelayTap::buffer.size() (in samples): " << buffer.size() << std::endl;
        }
        multiTapDelay->out( tapTimeInSamples(), buffer, time );
    }
    if(debugDelayTap){
        std::cout << "returning from DelayTap::out()" << std::endl;
    }
    return buffer;
}
void DelayTap::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        multiTapDelay->ResetVisitedStatus();
    }
}
void DelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
    
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
