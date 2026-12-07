// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/convolution/ConvolverDirect.hpp>
#include <cassert>

namespace lst
{

ConvolverDirect::ConvolverDirect (Buffer const & impulseResponse_, Source & signal)
:inputSignal (signal)
,impulseResponse (impulseResponse_)
{
    assert (impulseResponse_.size() > 0);
}

void ConvolverDirect::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());
    assert (impulseResponse.size() > 0);

    // get buffer from input signal
    Buffer const & input = inputSignal.out();
    assert (input.size() == output.size());

    const auto L = ringBuffer.size();

    // for each sample of input
    for (int t = 0; t < samplesRequested; ++t)
    {
        assert (samplesRequested <= input.size());
        assert (input.size() == output.size());

        // for each sample of IR
        for (int u = 0; u < impulseResponse.size(); ++u)
        {
            // multiply each sample from input buffer by that and
            // += to output or extra as appropriate.
            ringBuffer[(t + u + writeLocation) % L] += input[t] * impulseResponse[u];
        }
    }
    // For each sample of output,
    // copy over the corresponding sample in ring buffer,
    // zeroing out the ring buffer sample afterwards.
    for (int i = 0; i < samplesRequested; ++i)
    {
        const auto j = (i + writeLocation) % L;
        output[i] = ringBuffer[j];
        ringBuffer[j] = 0;
    }

    // increment the write head
    writeLocation += samplesRequested;
    if (writeLocation >= ringBuffer.size()) writeLocation -= ringBuffer.size();
}

Buffer const & ConvolverDirect::out() const
{
    assert (output.size() > 0);
    return output;
}

void ConvolverDirect::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
    ringBuffer.assign (framesPerBuffer + impulseResponse.size() - 1, 0);
}

std::vector<Source *> const & ConvolverDirect::children()
{
    return children_;
}

} // namespace lst
