
#include "SampleInterleaver.h"
#include <iostream>

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, std::size_t framesPerBuffer)
:mSoundSources(),
mGain(gain),
mVisited(false),
mFramesPerBuffer(framesPerBuffer)
{}

std::vector<double> const & SampleInterleaver::out(){

    if(!mVisited){
        for(int i=0; i<channels(); ++i){
            auto channelOutput = mSoundSources.at(i)->out();
            AddChannelToOutputBuffer(i,channelOutput);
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

void SampleInterleaver::AddInput(std::shared_ptr<SoundSource> input){
    mSoundSources.push_back(input);
    mBuffer.resize(channels()*mFramesPerBuffer);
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
