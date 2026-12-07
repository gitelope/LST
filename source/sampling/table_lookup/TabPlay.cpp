// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>

// a non-interpolating wavetable player (plays one sample per sample)
// speed dependent on sample rate

namespace lst
{

TabPlay::TabPlay (LookupTable const & table, bool repeat_)
:wavetable (table)
,repeat (repeat_)
{}

void TabPlay::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    for (int i=0; i < samplesRequested; ++i)
    {
        if (sampleIndex >= wavetable.size())
        {
            if (repeat)
            {
                //wrap phase before retrieving samples
                sampleIndex -= wavetable.size();
                buffer[i] = wavetable [sampleIndex++];
            }
            else
            {
                buffer[i] = 0; // return silence
            }
        }
        else
        {
            // retrieve samples
            buffer[i] = wavetable [sampleIndex++];
        }
    }
}

Buffer const & TabPlay::out() const
{
    return buffer;
}
void TabPlay::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    sampleIndex = 0;
    buffer.resize (framesPerBuffer);
}

std::vector<Source *> const & TabPlay::children()
{
    return children_;
}

} // namespace lst
