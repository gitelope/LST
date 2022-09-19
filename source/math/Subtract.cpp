
#include "Subtract.hpp"
#include <cassert>

namespace lst
{

Subtract::Subtract(Source & A, Source & B)
:sourceA(A)
,sourceB(B)
{}

// Source interface
void Subtract::Render (long long /*time*/, size_t samplesRequested)
{
    const auto A = sourceA.out();
    const auto B = sourceB.out();
    assert (A.size() == buffer.size());
    assert (B.size() == buffer.size());

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = A[i] - B[i];
    }
}

std::vector<double> Subtract::out() const
{
    return buffer;
}

void Subtract::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Subtract::children()
{
    return {&sourceA, &sourceB};
}
// end Source

} // namespace lst
