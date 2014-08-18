
#include "Delay.h"
#include <iostream>

//bad use of inheritance?  maybe composition would be better?
Delay::Delay(double delayTime,int maxDelayInSamples,int framesPerBuffer,double sampleRate, SoundSource * inputSignal):mWritableBuffer(maxDelayInSamples), mBuffer(framesPerBuffer,0){
    //InitializeWavetable();
    mSoundSource = inputSignal;
    mWriteLocation = 0;
    mReadLocation = mWriteLocation - delayTime * sampleRate;
    if(mReadLocation<0) mReadLocation += maxDelayInSamples;
    if(mReadLocation<0) std::cout << "warning: read pointer lags write pointer by more than a delay buffer" << std::endl;
    //std::cout << "starting read head: " << mReadLocation << std::endl;
    mVisited=false;
}
std::vector<double> const & Delay::fillBuffer(int length){
    if(!mVisited){
        //read in from SoundSource
        //store in mWritableBuffer
        WriteSamples(mSoundSource->fillBuffer(length));
        
        //read samples from mWritableBuffer
        //write samples to mBuffer
        for(int i=0; i < mBuffer.size(); i++){ //mBuffer.size() -> length ?
            mBuffer.at(i) = mWritableBuffer.amplitudeViaSample(mReadLocation);
            mReadLocation++;
            if(mReadLocation >= mWritableBuffer.length()){
                mReadLocation -= mWritableBuffer.length();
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
    for(int i=0; i<newSamples.size(); i++){
        mWritableBuffer.WriteAmplitude(mWriteLocation,newSamples.at(i));
        mWriteLocation++;
        if(mWriteLocation >= mWritableBuffer.length()){
            mWriteLocation -= mWritableBuffer.length();
        }
    }
}
