// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/multichannel/BufferConcatenator.hpp>
#include <cassert>

namespace lst
{

BufferConcatenator::BufferConcatenator (std::vector<Source *> && inputs_)
:inputs {std::move (inputs_)}
{}

void BufferConcatenator::Render (long long /*currentTimeInSamples*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());
    int i = 0;
    for (auto input : inputs)
    {
        Buffer const & inputBuffer = input->out();
        for (int j = 0; j < samplesRequested; ++j)
        {
            output [i++] = inputBuffer [j];
        }
        i += inputBuffer.size() - samplesRequested;
    }
    // Check that number of samples written is equal to the length of the output buffer.
    assert (i == output.size());
}

void BufferConcatenator::PrepareToPlay (double /*frameRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer * static_cast<int> (inputs.size()));
}

Buffer const & BufferConcatenator::out() const
{
    return output;
}

std::vector<Source *> const & BufferConcatenator::children()
{
    return inputs;
}

void BufferConcatenator::AddInput (Source & newInput)
{
    inputs.emplace_back (&newInput);
}

} // namespace lst
