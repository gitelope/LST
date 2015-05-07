
#include "SampleInterleaver.h"
#include <iostream>

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain, std::size_t framesPerBuffer)
:soundSources(),
mGain(gain),
alreadyVisited(false),
mFramesPerBuffer(framesPerBuffer)
{}

std::vector<double> const & SampleInterleaver::out(){
    if(!alreadyVisited){
        for(int i=0; i<channels(); ++i){
            auto channelOutput = soundSources.at(i)->out();
            AddChannelToOutputBuffer(i,channelOutput);
        }
        alreadyVisited = true;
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

void SampleInterleaver::AddInput(SharedSource input){
    soundSources.push_back(input);
    buffer.resize(channels()*mFramesPerBuffer);
}
void SampleInterleaver::ResetVisitedStatus(){
    if(alreadyVisited){
        for(auto & eachSource : soundSources){
            eachSource->ResetVisitedStatus();
        }
        alreadyVisited=false;
    }
}

long SampleInterleaver::channels() const{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    
    mFramesPerBuffer=framesPerBuffer;
    buffer.resize(channels()*mFramesPerBuffer);
    
    alreadyVisited=false;
    
    for(auto eachSource : soundSources){
        eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
