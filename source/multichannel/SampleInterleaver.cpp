// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/multichannel/SampleInterleaver.hpp>
#include <cassert>

namespace lst
{

SampleInterleaver::SampleInterleaver (double gain_, Source & left, Source & right)
:soundSources ({&left, &right})
,gain (gain_)
{}

SampleInterleaver::SampleInterleaver (double gain_, std::initializer_list<Source *> sources)
:gain (gain_)
{
    for (auto s : sources)
    {
        soundSources.push_back (s);
    }
}

void SampleInterleaver::Render (long long /*time*/, int samplesRequested)
{
    for (int i = 0; i < channels(); ++i)
    {
        const auto i_size = static_cast<std::size_t> (i);
        Buffer const & in = soundSources[i_size]->out();

        assert (samplesRequested <= in.size());
        for (int n = 0; n < samplesRequested; ++n)
        {
            buffer[channels() * n + i] = gain * in[n];
        }
    }
}

Buffer const & SampleInterleaver::out() const
{
    return buffer;
}

int SampleInterleaver::channels() const
{
    return static_cast<int> (soundSources.size());
}

void SampleInterleaver::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (channels() * framesPerBuffer);
}

std::vector<Source *> const & SampleInterleaver::children()
{
    return soundSources;
}

} // namespace lst
