
#include "SampleInterleaver.h"
#include <iostream>

static const bool debugSampleInterleaver = false;

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, std::size_t framesPerBuffer)
:mSoundSources(),
mGain(gain),
alreadyVisited(false),
mFramesPerBuffer(framesPerBuffer)
{}

std::vector<double> const & SampleInterleaver::out(){
    if(debugSampleInterleaver){
        std::cout << "SampleInterleaver::out()" << std::endl;
        std::cout << "channels: " << channels() << std::endl;
    }
    if(!alreadyVisited){
        for(int i=0; i<channels(); ++i){
            if(debugSampleInterleaver){
                std::cout << "channel: " << i << std::endl;
                std::cout << "framesPerBuffer: " << mFramesPerBuffer << std::endl;
                std::cout << "SampleInterleaver::buffer.size(): " << buffer.size() << std::endl;
            }
            auto channelOutput = mSoundSources.at(i)->out();
            if(debugSampleInterleaver){
                std::cout << "channelOutput.size(): " << channelOutput.size() << std::endl;
            }
            AddChannelToOutputBuffer(i,channelOutput);
        }
        alreadyVisited = true;
    }
    if(debugSampleInterleaver){
        std::cout << "returning from SampleInterleaver::out()" << std::endl;
    }
    return buffer;
}


void SampleInterleaver::AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer){
    int frame = 0;
    for(auto const & currentInput : inputBuffer){
        buffer[channels()*frame + channel] = mGain*currentInput;
        frame++;
    }
}

void SampleInterleaver::AddInput(std::shared_ptr<SoundSource> input){
    mSoundSources.push_back(input);
    buffer.resize(channels()*mFramesPerBuffer);
}
void SampleInterleaver::ResetVisitedStatus(){
    if(alreadyVisited){
        for(auto & eachSource : mSoundSources){
            eachSource->ResetVisitedStatus();
        }
        alreadyVisited=false;
    }
}

long SampleInterleaver::channels() const{ return mSoundSources.size(); }
