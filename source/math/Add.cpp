
#include "Add.hpp"
#include <cassert>

namespace lst
{

Add::Add(Source & A, Source & B)
:sourceA(&A)
,sourceB(&B)
{}

void Add::SetInputs(Source & A, Source & B)
{
    sourceA = &A;
    sourceB = &B;
}

// Source interface
void Add::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    const auto A = sourceA->out();
    const auto B = sourceB->out();

    assert (A.size() == buffer.size());
    assert (B.size() == buffer.size());

    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer [i] = A[i] + B[i];
    }
}

std::vector<double> Add::out() const
{
    return buffer;
}

void Add::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.assign (framesPerBuffer, 0);
}

std::vector<Source *> Add::children()
{
    return {sourceA,sourceB};
}
// end Source

} // namespace lst
