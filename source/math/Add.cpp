// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Add.hpp>
#include <cassert>

namespace lst
{

Add::Add (Source & A, Source & B)
:inputA (A)
,inputB_ptr (&B)
{}

void Add::SetSecondInput (Source & B)
{
    inputB_ptr = &B;
    children_[1] = inputB_ptr;
}

// Source interface
void Add::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());

    Buffer const & A = inputA.out();
    Buffer const & B = inputB_ptr->out();

    assert (A.size() == output.size());
    assert (B.size() == output.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        output[i] = A[i] + B[i];
    }
}

Buffer const & Add::out() const
{
    return output;
}

void Add::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> const & Add::children()
{
    return children_;
}
// end Source

} // namespace lst
