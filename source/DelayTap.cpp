
#include "DelayTap.h"
#include <iostream>
#include <cassert>

static const bool debugDelayTap = false;

DelayTap::DelayTap(std::shared_ptr<MultiTapDelay> & multitap,
                   double tapTime)
:multiTapDelay(multitap),
alreadyVisited(false),
tapTime(tapTime),
sampleRate(0)
{
    assert(multitap!=nullptr);
}

double DelayTap::tapTimeInSamples() const{
    return tapTime*sampleRate;
}
std::vector<double> const & DelayTap::out(){
    if(debugDelayTap){
        std::cout << "DelayTap::out()" << std::endl;
    }
    if(!alreadyVisited){
        if(debugDelayTap){
            std::cout << "tap time (in sample): " << tapTimeInSamples() << std::endl;
            std::cout << "DelayTap::buffer.size() (in samples): " << buffer.size() << std::endl;
        }
        multiTapDelay->out(tapTimeInSamples(),buffer);
        alreadyVisited = true;
    }
    if(debugDelayTap){
        std::cout << "returning from DelayTap::out()" << std::endl;
    }
    return buffer;
}
void DelayTap::ResetVisitedStatus(){
    if(alreadyVisited){
        multiTapDelay->ResetVisitedStatus();
        alreadyVisited = false;
    }
}
void DelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
    alreadyVisited = false;
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
}
