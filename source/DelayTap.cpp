
#include "DelayTap.h"
#include <iostream>

static const bool debugDelayTap = false;

DelayTap::DelayTap(std::shared_ptr<MultiTapDelay> & multitap,
                   double tapTime, std::size_t framesPerBuffer, double sampleRate)
:buffer(framesPerBuffer),
alreadyVisited(false),
tapTime(tapTime),
sampleRate(sampleRate)
{
    multiTapDelay = multitap; //can't this go in initialzation list?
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
