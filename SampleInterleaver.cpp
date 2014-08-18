
#include "SampleInterleaver.h"
#include <iostream>

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, int channels, int framesPerBuffer){
    
    mGain=gain; mChannels=channels;
    
    int samplesPerBuffer = mChannels*framesPerBuffer;
    mBuffer = std::vector<double> (samplesPerBuffer,0);
    
    mSoundSources = std::vector<SoundSource*>();
    
    //is this necessary?:
    for(int i=0; i < (samplesPerBuffer); i++){
        mBuffer.at(i)=0;
    }
    mVisited = false;
}

int SampleInterleaver::sizeOfBufferVector() const{ return static_cast<int>(mBuffer.size()); }

std::vector<double> const & SampleInterleaver::fillBuffer(int frames){
    
    if(!mVisited){
        for(int chan=0; chan<channels(); chan++){
            std::vector<double> currentBuffer = mSoundSources.at(chan)->fillBuffer(frames);
            //std::cout << "length of current buffer: " << currentBuffer.size() << std::endl;
            AddChannelToOutputBuffer(chan,currentBuffer);
        }
        mVisited = true;
    }
    return mBuffer;
}

void SampleInterleaver::AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer){
    //std::cout << "\nSampleInterleaver::AddChannelToOutputBuffer:" << std::endl;
    for(int frame=0; frame<inputBuffer.size(); frame++){
        
        long index = channels()*frame+channel;
        //std::cout << "writing to buffer index " << index << std::endl;
        mBuffer.at(index) = inputBuffer.at(frame);
        //std::cout <<  "write sucessfull." << std::endl;
    }
}

bool SampleInterleaver::SetInput(int channel, SoundSource * input){
    //std::cout << "\nSampleInterleaver::SetInput(): " << std::endl;
    //std::cout << "size of buffer vector: " << mBuffer.size() <<  std::endl;
    
    if(channel < mChannels){
        mSoundSources.push_back(input);
        return true;
    }
    else{
        std::cout << "registering channel" << std::endl;
        std::cout << "channels: " << channels() << std::endl;
        std::cout << "warning: the maximum number of sound sources has already been registered by channel interleaver." << std::endl;
        return false;
    }
}
void SampleInterleaver::ResetVisitedStatus(){
    if(mVisited){
        for(int i=0; i<mSoundSources.size(); i++){
            mSoundSources.at(i)->ResetVisitedStatus();
        }
        mVisited=false;
    }
}

long SampleInterleaver::channels() const{ return mSoundSources.size(); }
