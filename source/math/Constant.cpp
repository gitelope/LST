// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Constant.hpp>

namespace lst
{

Constant::Constant (double value)
:mValue (value)
{}

double Constant::value() const
{ return mValue; }

void Constant::Render (long long /*time*/, int /*samplesRequested*/)
{}

Buffer const & Constant::out() const
{ return buffer; }

void Constant::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer, mValue);
}

std::vector<Source *> const & Constant::children()
{
    return children_;
}

} // namespace lst
