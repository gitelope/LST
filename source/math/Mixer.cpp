
#include "Mixer.hpp"
#include <cassert>

namespace lst
{

Mixer::Mixer(double masterGain)
:masterGain(masterGain)
,sampleRate(0)
{}

void Mixer::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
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
    return soundSources;
}

void Mixer::AddSource(Source & source, double gain)
{
    soundSources.emplace_back(&source);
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

} // namespace lst
