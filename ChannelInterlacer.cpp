
#include "ChannelInterlacer.h"
#include "SoundSource.h"
#include <iostream>

//*******This has not been used recently*********
//It's not concrete at the moment.

ChannelInterlacer::ChannelInterlacer(double gain, int framesPerBuffer){
    
    mGain=gain;
    mFramesPerBuffer=framesPerBuffer;
    
    //mSoundSources = std::vector<SoundSource*>();
}
//delete.  just for debugging:
int ChannelInterlacer::sizeOfBufferVector() const{ return (int)bufferVector.size(); }
std::vector<double> const & ChannelInterlacer::fillBuffer(int frames){
    for(int chan=0; chan<channels(); chan++){
        std::vector<double> currentBuffer = mSoundSources.at(chan)->fillBuffer(frames);
        AddChannelToOutputBuffer(chan,currentBuffer);
    }
    return bufferVector;
}
void ChannelInterlacer::toArray(std::vector<double> const & vector, double * array){
    for(int i=0; i < vector.size(); i++) array[i]=vector[i];
}

void ChannelInterlacer::AddInput(SoundSource * input){
    mSoundSources.push_back(input);
    int samplesPerBuffer = channels()*mFramesPerBuffer;
    bufferVector.resize(samplesPerBuffer,0);
    //bufferVector = std::vector<double>(samplesPerBuffer,0);
}

long ChannelInterlacer::channels() const{return mSoundSources.size();}
void ChannelInterlacer::AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer){
    for(int frame=0; frame<inputBuffer.size(); frame++){
        long index = channels()*frame+channel;
        bufferVector.at(index) = inputBuffer.at(frame);
    }
}