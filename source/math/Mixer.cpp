
#include "Mixer.hpp"
#include <cassert>

namespace lst
{

Mixer::Mixer (double masterGain)
:masterGain (masterGain)
{}

void Mixer::Render (long long /*time*/, int samplesRequested)
{
    ZeroBuffer ();
    assert (static_cast<int>(soundSources.size()) == gains.size());
    for (int i = 0; i < gains.size(); ++i)
    {
        const auto i_size = static_cast<size_t>(i);
        AddToBuffer (soundSources[i_size]->out(), gains[i], samplesRequested);
    }
}
Buffer const & Mixer::out() const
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
    assert (gains.size() == static_cast<int>(soundSources.size()));
}

void Mixer::AddToBuffer (Buffer const & v, double channelGain, int samplesRequested)
{
    assert (samplesRequested <= output.size());
    const double gain = masterGain * channelGain;
    for (int i=0; i < samplesRequested; ++i)
    {
        output[i] += gain * v[i];
    }
}
void Mixer::ZeroBuffer()
{
    for (auto & eachSample : output) eachSample = 0;
}
void Mixer::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

} // namespace lst
