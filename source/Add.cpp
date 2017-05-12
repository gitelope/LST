
#include "Add.h"
#include <cassert>

Add::Add()
{}

Add::Add(SharedSource & A, SharedSource & B)
:
sourceA(A),
sourceB(B)
{}

void Add::SetInputs(SharedSource & A, SharedSource & B)
{
    assert(A != nullptr); sourceA=A;
    assert(B != nullptr); sourceB=B;
}
void Add::ComputeSum(std::vector<double> const & A, std::vector<double> const & B)
{
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer)
    {
        current = A[i] + B[i];
        i++;
    }
}

/* Source ABC */

void Add::Render(long long time)
{
    assert(sourceA!=nullptr);
    assert(sourceB!=nullptr);
    ComputeSum( sourceA->out(), sourceB->out() );
}

std::vector<double> Add::out() const
{
    return buffer;
}

void Add::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Add::children()
{
    return {sourceA.get(),sourceB.get()};
}

/* end Source */
