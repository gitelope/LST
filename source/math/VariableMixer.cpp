// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/VariableMixer.hpp>
#include <cassert>

namespace lst
{

VariableMixer::VariableMixer (Source & masterGain_)
:masterGain (masterGain_)
{}

void VariableMixer::AddSource (Source & source, Source & gain)
{
    soundSources.push_back (&source);
    children_.push_back (&source);

    gains.push_back (&gain);
    children_.push_back (&gain);
}

void VariableMixer::Render (long long /*time*/, int samplesRequested)
{
    assert (gains.size() == soundSources.size());

    output.zero();

    // Accumulate inputs.
    for (std::size_t i=0; i<soundSources.size(); i++)
    {
        Buffer const & in = soundSources[i]->out();
        Buffer const & channelGain = gains[i]->out();

        assert (samplesRequested <= output.size());

        for(int n=0; n < samplesRequested; ++n)
        {
            output[n] +=  channelGain[n] * in[n];
        }
    }

    // Apply master gain.
    Buffer const & masterGainIn = masterGain.out();
    for (int n=0; n < samplesRequested; ++n)
    {
        output[n] *=  masterGainIn[n];
    }
}
Buffer const & VariableMixer::out() const
{
    return output;
}
std::vector<Source *> const & VariableMixer::children()
{
    return children_;
};

void VariableMixer::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

} // namespace lst
