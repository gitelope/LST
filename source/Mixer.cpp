
#include "Mixer.h"
#include <cassert>

Mixer::Mixer()
:masterGain(1),
sampleRate(0)
{}

Mixer::Mixer(double masterGain)
:masterGain(masterGain),
sampleRate(0)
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
void Mixer::Render(long long time)
{
    ZeroBuffer();
    for(std::size_t i=0; i<soundSources.size(); i++)
    {
        AddToBuffer(soundSources.at(i)->out(),gains.at(i));
    }
}
std::vector<double> Mixer::out() const
{
    return buffer;
}
std::vector<Source *> Mixer::children()
{
    auto result = std::vector<Source *>(soundSources.size());
    for(size_t i=0; i<soundSources.size(); ++i)
    {
        result[i] = soundSources[i].get();
    }
    return result;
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
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}
