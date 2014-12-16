
#include "DelayTap.h"

DelayTap::DelayTap(std::shared_ptr<MultiTapDelay> & multitap,
                   double tapTime, int framesPerBuffer, double sampleRate)
:mBuffer(framesPerBuffer,0)
{
    mMultiTapDelay = multitap;
    mVisited = false;
    mTapTime=tapTime;
    mSampleRate=sampleRate;
}
double DelayTap::tapTimeInSamples() const{
    return mTapTime*mSampleRate;
}
std::vector<double> const & DelayTap::fillBuffer(size_t length){
    if(!mVisited){
        mMultiTapDelay->fillBuffer(tapTimeInSamples(),mBuffer);
        mVisited = true;
    }
    return mBuffer;
}
void DelayTap::ResetVisitedStatus(){
    if(mVisited){
        mMultiTapDelay->ResetVisitedStatus();
        mVisited = false;
    }
}
