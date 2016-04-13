
#include "SampleInterleaver.h"
#include <iostream>
#include <cassert>

SampleInterleaver::SampleInterleaver(){}

SampleInterleaver::SampleInterleaver(double gain)
:soundSources(),
gain(gain),
sampleRate(0),
alreadyVisited(false),
prepared(false),
framesPerBuffer(0)
{}

std::vector<double> const & SampleInterleaver::out( unsigned long long int time )
{
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;

        for(int i=0; i<channels(); ++i)
        {
            auto channelOutput = soundSources.at(i)->out(time);

            assert(buffer.size()>0);
            AddChannelToOutputBuffer(i,channelOutput);
        }
    }
    return buffer;
}


void SampleInterleaver::AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer){
    int frame = 0;
    for(auto const & currentInput : inputBuffer){
        buffer[channels()*frame + channel] = gain*currentInput;
        frame++;
    }
}

void SampleInterleaver::AddInput(SharedSource input){
    soundSources.push_back(input);
    buffer.resize(channels()*framesPerBuffer);
}
void SampleInterleaver::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        for(auto & eachSource : soundSources){
            eachSource->ResetVisitedStatus();
        }
    }
}

long SampleInterleaver::channels() const{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        prepared = true;
        alreadyVisited = false;
        this->sampleRate = sampleRate;
        this->framesPerBuffer = framesPerBuffer;
        buffer.resize(channels()*this->framesPerBuffer);

        for(auto eachSource : soundSources){
            eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
        }
    }
}
