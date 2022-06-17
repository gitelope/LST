
#include "Cosine.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

Cosine::Cosine(Source & input)
:input(input)
,sampleRate(0)
{}

// Source interface
void Cosine::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    const auto inputSignal = input.out();

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer [i] = cos (inputSignal [i]);
    }
}

std::vector<double> Cosine::out() const
{
    return buffer;
}

void Cosine::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.assign (framesPerBuffer, 0);
}

std::vector<Source *> Cosine::children()
{
    return {&input};
}
// end Source

} // namespace lst
