
#include "Delay.h"
#include <iostream>

Delay::Delay(double delayTime, int maxDelayInSamples,
             std::size_t framesPerBuffer, double sampleRate,
             std::shared_ptr<SoundSource> & inputSignal)
:mTable(maxDelayInSamples),
mBuffer(framesPerBuffer,0)
{
    mSoundSource = inputSignal;
    mWriteLocation = 0;
    mReadLocation = mWriteLocation - delayTime * sampleRate;
    if(mReadLocation<0) mReadLocation += maxDelayInSamples;
    if(mReadLocation<0) std::cout << "warning: read pointer lags write pointer by more than a delay buffer" << std::endl;
    mVisited=false;
}
std::vector<double> const & Delay::out(){
    if(!mVisited){
        //read in from SoundSource
        //store in mTable
        WriteSamples(mSoundSource->out());
        
        //read samples from mTable
        //write samples to mBuffer
        for(auto & eachSample : mBuffer){
            eachSample = mTable.amplitudeViaSample(mReadLocation);
            mReadLocation++;
            if(mReadLocation >= mTable.length()){
                mReadLocation -= mTable.length();
            }
        }
        mVisited = true;
    }
    return mBuffer;
}
void Delay::ResetVisitedStatus(){
    if(mVisited){
        mSoundSource->ResetVisitedStatus();
        mVisited=false;
    }
}
void Delay::WriteSamples(std::vector<double> const & newSamples){
    for(size_t i=0; i<newSamples.size(); i++){
        mTable.WriteSample(mWriteLocation,newSamples[i]);
        mWriteLocation++;
        if(mWriteLocation >= mTable.length()){
            mWriteLocation -= mTable.length();
        }
    }
}
