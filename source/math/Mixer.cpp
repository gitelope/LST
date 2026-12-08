// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Mixer.hpp>
#include <cassert>

namespace lst
{

Mixer::Mixer (double masterGain_)
:masterGain (masterGain_)
{}

void Mixer::Render (long long /*time*/, int samplesRequested)
{
    output.zero();

    assert (static_cast<int>(soundSources.size()) == gains.size());

    // for each input source
    for (int i = 0; i < gains.size(); ++i)
    {
        const auto i_size = static_cast<std::size_t> (i);

        // acquire input buffer
        Buffer const & in = soundSources[i_size]->out();
        const double gain = masterGain * gains[i];

        assert (samplesRequested <= output.size());
        assert (in.size() == output.size());

        // calculate output buffer
        for (int n=0; n < samplesRequested; ++n)
        {
            output[n] += gain * in[n];
        }
    }
}
Buffer const & Mixer::out() const
{
    return output;
}
std::vector<Source *> const & Mixer::children()
{
    return soundSources;
}

void Mixer::AddSource (Source & source, double gain)
{
    soundSources.push_back (&source);
    gains.push_back (gain);
    assert (gains.size() == static_cast<int>(soundSources.size()));
}

void Mixer::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

} // namespace lst
