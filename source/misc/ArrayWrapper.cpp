// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/misc/ArrayWrapper.hpp>
#include <cassert>

namespace lst
{

void ArrayWrapper::Render (long long /*time*/, int /*samplesRequested*/)
{}

Buffer const & ArrayWrapper::out() const
{
    return outputBuffer;
}

void ArrayWrapper::PrepareToPlay (double /*frameRate*/, int framesPerBuffer)
{
    outputBuffer.resize (framesPerBuffer);
}

std::vector<Source *> const & ArrayWrapper::children()
{
    return children_;
}

} // namespace lst
