
#include "VariableDelayTap.h"
#include <iostream>
#include <cassert>

static const bool debugVariableDelayTap = false;

VariableDelayTap::VariableDelayTap(std::shared_ptr<MultiTapDelay> & multitap,
                           SharedSource & tapTime,
                           std::size_t framesPerBuffer, double sampleRate)
:multiTapDelay(multitap),
buffer(framesPerBuffer),
alreadyVisited(false),
tapTime(tapTime),
sampleRate(sampleRate)
{}
//double VariableDelayTap::tapTimeInSamples() const{
//    return tapTime*sampleRate;
//}
std::vector<double> const & VariableDelayTap::out(){
    if(debugVariableDelayTap){
        std::cout << "VariableDelayTap::out()" << std::endl;
    }
    if(!alreadyVisited){
        if(debugVariableDelayTap){
            std::cout << "DelayTap::buffer.size() (in samples): " << buffer.size() << std::endl;
        }
        assert(multiTapDelay!=nullptr);
        assert(tapTime!=nullptr);
        assert(buffer.size()!=0);
        multiTapDelay->out(tapTime,sampleRate,buffer);
        alreadyVisited = true;
    }
    if(debugVariableDelayTap){
        std::cout << "returning from DelayTap::out()" << std::endl;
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
