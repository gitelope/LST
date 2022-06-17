
#include "Gain.hpp"
#include <cassert>

namespace lst
{

Gain::Gain(double gain, Source & input)
:input(input)
,gain(gain)
{}

void Gain::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    auto const & inputSignal = input.out();
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer [i] = inputSignal [i] * gain;
    }
}

std::vector<double> Gain::out() const
{
    return buffer;
}

void Gain::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.assign (framesPerBuffer, 0);
}

std::vector<Source *> Gain::children()
{
    return {&input};
}

} // namespace lst
