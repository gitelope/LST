
#include "SquareRoot.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

SquareRoot::SquareRoot (Source & input)
:input (input)
{}

// Source interface
void SquareRoot::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    const auto inputSignal = input.out();
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = sqrt (inputSignal[i]);
    }
}
std::vector<double> SquareRoot::out() const
{
    return buffer;
}
void SquareRoot::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize (framesPerBuffer, 0);
}
std::vector<Source *> SquareRoot::children()
{
    return {&input};
}
// end Source

} // namespace lst
