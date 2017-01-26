
#include "SampleInterleaver.h"
#include <iostream>
#include <cassert>

void SampleInterleaver::ResetVisitedStatus(){}

SampleInterleaver::SampleInterleaver(double gain)
:
gain(gain),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false),
framesPerBuffer(0)
{}

std::vector<double> SampleInterleaver::out( long long time )
{
    if( time > currentTimeInSamples)
    {
        currentTimeInSamples = time;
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


void SampleInterleaver::AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer)
{
    size_t frame = 0;
    for(auto const & currentInput : inputBuffer)
    {
        buffer[ channels()*frame++ + channel ] = gain * currentInput;
    }
}

void SampleInterleaver::AddInput(SharedSource input)
{
    soundSources.push_back(input);
    buffer.resize(channels()*framesPerBuffer);
}

long SampleInterleaver::channels() const{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        prepared = true;
        currentTimeInSamples = -1;
        
        this->sampleRate = sampleRate;
        this->framesPerBuffer = framesPerBuffer;
        buffer.resize(channels()*this->framesPerBuffer);

        for(auto eachSource : soundSources)
        {
            eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
        }
    }
}
