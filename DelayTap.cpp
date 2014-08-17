
#include "DelayTap.h"

DelayTap::DelayTap(MultitapDelay * multitap, double tapTime, int framesPerBuffer, double sampleRate):mBuffer(framesPerBuffer,0){
    mMultitapDelay = multitap;
    //mTapSize = tapLength;
    mVisited = false;
    mTapTime=tapTime;
    mSampleRate=sampleRate;
    //std::cout << "At construction, DelayTap::mBuffer has length " << mBuffer.size() << std::endl;
}
std::vector<double> const & DelayTap::fillBuffer(int length){
    //std::cout << "----------------------------------------" << std::endl;
    //std::cout << "DelayTap::fillBuffer()" << std::endl;
    if(!mVisited){
        //std::cout << "tapTimeInSamples(): " << tapTimeInSamples() << std::endl;
        mMultitapDelay->fillBuffer(tapTimeInSamples(),mBuffer);
        //std::cout << "DelayTap::mBuffer has length " << mBuffer.size() << std::endl;
        for(int i=0; i<mBuffer.size(); i++){
            //std::cout << mBuffer.at(i) << " ";
        }
        //std::cout << endl;
        mVisited = true;
    }
    return mBuffer;
}
void DelayTap::ResetVisitedStatus(){
    if(mVisited){
        mMultitapDelay->ResetVisitedStatus();
        mVisited = false;
    }
}
double DelayTap::tapTimeInSamples() const{
    return mTapTime*mSampleRate;
}