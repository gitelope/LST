
#include "ConvolverDirect.hpp"
#include <cassert>

namespace lst
{

ConvolverDirect::ConvolverDirect (std::vector<double> const & impulseResponse, Source & signal)
:inputSignal (&signal)
,impulseResponse (impulseResponse)
{
    assert (impulseResponse.size() > 0);
}

void ConvolverDirect::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= output.size());
    assert (impulseResponse.size() > 0);

    // get buffer from input signal
    auto const & input = inputSignal->out();
    assert (input.size() == output.size());

    const auto L = ringBuffer.size();

    // for each sample of input
    for (size_t t = 0; t < samplesRequested; ++t)
    {
        assert (samplesRequested <= input.size());
        assert (input.size() == output.size());
        
        // for each sample of IR
        for (size_t u = 0; u < impulseResponse.size(); ++u)
        {
            // multiply each sample from input buffer by that and
            // += to output or extra as appropriate.
            const double value = input[t] * impulseResponse[u];
            ringBuffer[(t + u + writeLocation) % L] += value;
        }
    }
    // For each sample of output,
    // copy over the corresponding sample in ring buffer,
    // zeroing out the ring buffer sample afterwards.
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        const auto j = (i + writeLocation) % L;
        output[i] = ringBuffer[j];
        ringBuffer[j] = 0;
    }

    // increment the write head
    writeLocation += samplesRequested;
    if (writeLocation >= ringBuffer.size()) writeLocation -= ringBuffer.size();
}

std::vector<double> ConvolverDirect::out() const
{
    assert (output.size() > 0);
    return output;
}

void ConvolverDirect::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer )
{
    output.resize (framesPerBuffer);
    ringBuffer.assign (framesPerBuffer + impulseResponse.size() - 1, 0);
}

std::vector<Source *> ConvolverDirect::children()
{
    return {inputSignal};
}
    
} // namespace lst
