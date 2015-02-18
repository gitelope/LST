
#include "Delay.h"
#include <iostream>

Delay::Delay(double delayTime, int maxDelayInSamples,
             std::size_t framesPerBuffer, double sampleRate,
             std::shared_ptr<SoundSource> & inputSignal)
:mTable(maxDelayInSamples),
buffer(framesPerBuffer,0)
{
    mSoundSource = inputSignal;
    mWriteLocation = 0;
    mReadLocation = mWriteLocation - delayTime * sampleRate;
    if(mReadLocation<0) mReadLocation += maxDelayInSamples;
    if(mReadLocation<0) std::cout << "warning: read pointer lags write pointer by more than a delay buffer" << std::endl;
    alreadyVisited=false;
}
std::vector<double> const & Delay::out(){
    if(!alreadyVisited){
        //read in from SoundSource
        //store in mTable
        WriteSamples(mSoundSource->out());
        
        //read samples from mTable
        //write samples to buffer
        for(auto & eachSample : buffer){
            eachSample = mTable.amplitudeViaSample(mReadLocation);
            mReadLocation++;
            if(mReadLocation >= mTable.length()){
                mReadLocation -= mTable.length();
            }
        }
        alreadyVisited = true;
    }
    return buffer;
}
void Delay::ResetVisitedStatus(){
    if(alreadyVisited){
        mSoundSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void Delay::WriteSamples(std::vector<double> const & newSamples){
    for(auto const & eachSample : newSamples){
        mTable.WriteSample(mWriteLocation,eachSample);
        mWriteLocation++;
        if(mWriteLocation >= mTable.length()){
            mWriteLocation -= mTable.length();
        }
    }
}
