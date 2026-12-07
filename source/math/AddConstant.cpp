// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/AddConstant.hpp>
#include <cassert>

namespace lst
{

AddConstant::AddConstant (Source & input_, double constant_)
:input (input_)
,constant (constant_)
{}

// Source interface
void AddConstant::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());

    auto const & in = input.out();

    assert (in.size() == output.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        output[i] = in[i] + constant;
    }
}

Buffer const & AddConstant::out() const
{
    return output;
}

void AddConstant::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> const & AddConstant::children()
{
    return children_;
}
// end Source

} // namespace lst
