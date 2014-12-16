
#include "SampleInterleaver.h"
#include <iostream>

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, int framesPerBuffer)
:mSoundSources(),
mGain(gain),
mVisited(false)
{}

std::vector<double> const & SampleInterleaver::fillBuffer(size_t frames){

    mBuffer = std::vector<double>(channels()*frames,0);

    if(!mVisited){
        for(int channel=0; channel<channels(); channel++){
            auto channelOutput = mSoundSources.at(channel)->fillBuffer(frames);
            AddChannelToOutputBuffer(channel,channelOutput);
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
