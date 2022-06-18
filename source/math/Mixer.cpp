
#include "Mixer.hpp"
#include <cassert>

namespace lst
{

Mixer::Mixer (double masterGain)
:masterGain (masterGain)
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
    return output;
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
    assert (samplesRequested <= output.size());
    const double gain = masterGain * channelGain;
    for (std::size_t i=0; i < samplesRequested; ++i)
    {
        output[i] += gain * v[i];
    }
}
void Mixer::ZeroBuffer()
{
    for (auto & eachSample : output) eachSample = 0;
}
void Mixer::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

} // namespace lst
