
#include "Mixer.h"
#include <cassert>

void Mixer::ResetVisitedStatus(){}

Mixer::Mixer()
:masterGain(1),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false)
{}

Mixer::Mixer(double masterGain)
:masterGain(masterGain),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false)
{}

void Mixer::SetChannelGain(std::size_t channel, double gain)
{
    assert(channel<=gains.size() && gains.size()==soundSources.size());
    gains[channel] = gain;
}
void Mixer::SetMasterGain(double gain)
{
    masterGain = gain;
}
std::vector<double> Mixer::out( long long time )
{
    assert(prepared);
    if (time > currentTimeInSamples)
    {
        currentTimeInSamples = time;
        prepared = false;
        ZeroBuffer();
        for(std::size_t i=0; i<soundSources.size(); i++)
        {
            AddToBuffer(soundSources.at(i)->out(time),gains.at(i));
        }
    }
    return buffer;
}

void Mixer::AddSource(SharedSource & source, double gain)
{
    soundSources.push_back(source);
    gains.push_back(gain);
}

void Mixer::AddToBuffer(std::vector<double> const & v, double channelGain)
{
    const double gain = masterGain * channelGain;
    for(std::size_t i=0; i < buffer.size(); i++)
    {
        buffer.at(i) += gain * v.at(i);
    }
}
void Mixer::ZeroBuffer()
{
    for( auto & eachSample : buffer ) eachSample = 0;
}
void Mixer::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        for(auto eachSource : soundSources)
        {
            assert(eachSource != nullptr);
            eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
        }
    }
}
