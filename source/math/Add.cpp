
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

void Add::ComputeSum(std::vector<double> const & A, std::vector<double> const & B)
{
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer)
    {
        current = A[i] + B[i];
        ++i;
    }
}

// Source interface
void Add::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    ComputeSum( sourceA->out(), sourceB->out() );
}

std::vector<double> Add::out() const
{
    return buffer;
}

void Add::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Add::children()
{
    return {sourceA,sourceB};
}
// end Source

} // namespace lst
