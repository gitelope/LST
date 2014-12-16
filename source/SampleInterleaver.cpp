
#include "SampleInterleaver.h"
#include <iostream>

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, int channels, int framesPerBuffer)
:mSoundSources(),
mChannels(channels),
mGain(gain),
mBuffer(channels*framesPerBuffer,0),
mVisited(false)
{}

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
    int frame = 0;
    for(auto const & currentInput : inputBuffer){
        mBuffer[channels()*frame + channel] = mGain*currentInput;
        frame++;
    }
}

bool SampleInterleaver::SetInput(int channel, std::shared_ptr<SoundSource> & input){
    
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
        for(size_t i=0; i<mSoundSources.size(); i++){
            mSoundSources.at(i)->ResetVisitedStatus();
        }
        mVisited=false;
    }
}

long SampleInterleaver::channels() const{ return mSoundSources.size(); }
