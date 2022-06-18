
#include "Multiply.hpp"
#include <cassert>

namespace lst
{

Multiply::Multiply (Source & A, Source & B)
:sourceA (A)
,sourceB (B)
{}

void Multiply::Render (long long /*time*/, size_t samplesRequested)
{
    const auto A = sourceA.out();
    const auto B = sourceB.out();

    assert (A.size() == output.size());
    assert (B.size() == output.size());

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        output[i] = A[i] * B[i];
    }
}

std::vector<double> Multiply::out() const
{
    return output;
}

void Multiply::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> Multiply::children()
{
    return children_;
}

} // namespace lst
