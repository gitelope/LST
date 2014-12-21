
#include "DelayTap.h"
#include <iostream>

static const bool debugDelayTap = false;

DelayTap::DelayTap(std::shared_ptr<MultiTapDelay> & multitap,
                   double tapTime, std::size_t framesPerBuffer, double sampleRate)
:mBuffer(framesPerBuffer)
{
    mMultiTapDelay = multitap;
    mVisited = false;
    mTapTime=tapTime;
    mSampleRate=sampleRate;
}
double DelayTap::tapTimeInSamples() const{
    return mTapTime*mSampleRate;
}
std::vector<double> const & DelayTap::out(){
    if(debugDelayTap){
        std::cout << "DelayTap::out()" << std::endl;
    }
    if(!mVisited){
        if(debugDelayTap){
            std::cout << "tap time (in sample): " << tapTimeInSamples() << std::endl;
            std::cout << "DelayTap::mBuffer.size() (in samples): " << mBuffer.size() << std::endl;
        }
        mMultiTapDelay->out(tapTimeInSamples(),mBuffer);
        mVisited = true;
    }
    if(debugDelayTap){
        std::cout << "returning from DelayTap::out()" << std::endl;
    }
    return mBuffer;
}
void DelayTap::ResetVisitedStatus(){
    if(mVisited){
        mMultiTapDelay->ResetVisitedStatus();
        mVisited = false;
    }
}
