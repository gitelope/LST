
#include "Cosine.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

Cosine::Cosine (Source & input)
:input (input)
{}

// Source interface
void Cosine::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= output.size());

    const auto inputSignal = input.out();

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        output [i] = cos (inputSignal [i]);
    }
}

std::vector<double> Cosine::out() const
{
    return output;
}

void Cosine::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> Cosine::children()
{
    return children_;
}
// end Source

} // namespace lst
