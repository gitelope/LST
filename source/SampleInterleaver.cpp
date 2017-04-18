
#include "SampleInterleaver.h"
#include <iostream>
#include <cassert>

SampleInterleaver::SampleInterleaver(double gain)
:
gain(gain),
framesPerBuffer(0)
{}

void SampleInterleaver::Render(long long time)
{
    for(int i=0; i<channels(); ++i)
    {
        auto channelOutput = soundSources.at(i)->out();
        
        assert(buffer.size()>0);
        AddChannelToOutputBuffer(i,channelOutput);
    }
}
std::vector<double> SampleInterleaver::out() const
{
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

void SampleInterleaver::AddInput(SharedSource & input)
{
    soundSources.push_back(input);
    buffer.resize(channels()*framesPerBuffer);
}

long SampleInterleaver::channels() const{ return soundSources.size(); }

void SampleInterleaver::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    this->framesPerBuffer = framesPerBuffer;
    buffer.resize(channels()*this->framesPerBuffer);
}
