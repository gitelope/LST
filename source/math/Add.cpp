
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
void Add::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    Buffer const & A = sourceA->out();
    Buffer const & B = sourceB->out();

    assert (A.size() == buffer.size());
    assert (B.size() == buffer.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        buffer [i] = A[i] + B[i];
    }
}

Buffer const & Add::out() const
{
    return buffer;
}

void Add::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

std::vector<Source *> Add::children()
{
    return {sourceA,sourceB};
}
// end Source

} // namespace lst
