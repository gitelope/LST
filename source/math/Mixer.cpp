
#include "Mixer.hpp"
#include <cassert>

namespace lst
{

Mixer::Mixer (double masterGain)
:masterGain (masterGain)
,sampleRate (0)
{}

void Mixer::Render (long long /*time*/, size_t samplesRequested)
{
    ZeroBuffer ();
    for (std::size_t i = 0; i < soundSources.size(); ++i)
    {
        AddToBuffer (soundSources[i]->out(), gains[i], samplesRequested);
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

void Mixer::AddSource (Source & source, double gain)
{
    soundSources.emplace_back (&source);
    gains.push_back (gain);
    assert (gains.size() == soundSources.size());
}

void Mixer::AddToBuffer (std::vector<double> const & v, double channelGain, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    const double gain = masterGain * channelGain;
    for (std::size_t i=0; i < samplesRequested; ++i)
    {
        buffer[i] += gain * v[i];
    }
}
void Mixer::ZeroBuffer()
{
    for (auto & eachSample : buffer) eachSample = 0;
}
void Mixer::PrepareToPlay (double sampleRate_, std::size_t framesPerBuffer)
{
    sampleRate = sampleRate_;
    buffer.assign (framesPerBuffer, 0);
}

} // namespace lst
