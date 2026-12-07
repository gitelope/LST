// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/multichannel/MonoToStereo.hpp>
#include <cassert>

namespace lst
{

MonoToStereo::MonoToStereo (Source & monoSource)
:source (monoSource)
{}

void MonoToStereo::Render (long long /*time*/, int samplesRequested)
{
    Buffer const & monoBuffer = source.out();
    assert (samplesRequested <= monoBuffer.size());

    for (int i=0; i < samplesRequested; ++i)
    {
        interleavedStereoBuffer[2*i+1]
        = interleavedStereoBuffer[2*i]
        = monoBuffer[i];
    }
}

Buffer const & MonoToStereo::out() const
{
    return interleavedStereoBuffer;
}

void MonoToStereo::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    interleavedStereoBuffer.resize (2 * framesPerBuffer);
}

std::vector<Source *> const & MonoToStereo::children()
{
    return children_;
}

} // namespace lst
