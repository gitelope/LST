
#include "Multiply.hpp"
#include <cassert>

namespace lst
{

Multiply::Multiply(Source & A, Source & B)
:sourceA(A)
,sourceB(B)
,sampleRate(0)
{}

void Multiply::Render (long long /*time*/, size_t samplesRequested)
{
    const auto A = sourceA.out();
    const auto B = sourceB.out();

    assert (A.size() == buffer.size());
    assert (B.size() == buffer.size());

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = A[i] * B[i];
    }
}

std::vector<double> Multiply::out() const
{
    return buffer;
}

void Multiply::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.assign (framesPerBuffer, 0);
}

std::vector<Source *> Multiply::children()
{
    return {&sourceA, &sourceB};
}

} // namespace lst
