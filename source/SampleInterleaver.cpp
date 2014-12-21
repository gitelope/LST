
#include "SampleInterleaver.h"
#include <iostream>

static const bool debugSampleInterleaver = false;

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, std::size_t framesPerBuffer)
:mSoundSources(),
mGain(gain),
mVisited(false),
mFramesPerBuffer(framesPerBuffer)
{}

std::vector<double> const & SampleInterleaver::out(){
    if(debugSampleInterleaver){
        std::cout << "SampleInterleaver::out()" << std::endl;
        std::cout << "channels: " << channels() << std::endl;
    }
    if(!mVisited){
        for(int i=0; i<channels(); ++i){
            if(debugSampleInterleaver){
                std::cout << "channel: " << i << std::endl;
                std::cout << "framesPerBuffer: " << mFramesPerBuffer << std::endl;
                std::cout << "SampleInterleaver::mBuffer.size(): " << mBuffer.size() << std::endl;
            }
            auto channelOutput = mSoundSources.at(i)->out();
            if(debugSampleInterleaver){
                std::cout << "channelOutput.size(): " << channelOutput.size() << std::endl;
            }
            AddChannelToOutputBuffer(i,channelOutput);
        }
        mVisited = true;
    }
    if(debugSampleInterleaver){
        std::cout << "returning from SampleInterleaver::out()" << std::endl;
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
        for(auto & eachSource : mSoundSources){
            eachSource->ResetVisitedStatus();
        }
        mVisited=false;
    }
}

long SampleInterleaver::channels() const{ return mSoundSources.size(); }
