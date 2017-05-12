
#include "Subtract.h"
#include <cassert>

Subtract::Subtract()
{}

Subtract::Subtract(SharedSource & A, SharedSource & B)
:
sourceA(A),
sourceB(B)
{
    assert(A != nullptr);
    assert(B != nullptr);
}

void Subtract::SetInputs(SharedSource & A, SharedSource & B)
{
    assert(A != nullptr); sourceA = A;
    assert(B != nullptr); sourceB = B;
}

void Subtract::ComputeDifference(std::vector<double> const & A, std::vector<double> const & B)
{
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer)
    {
        current = A[i] - B[i];
        i++;
    }
}

/* Source ABC */
void Subtract::Render(long long time)
{
    assert(sourceA!=nullptr);
    assert(sourceB!=nullptr);
    ComputeDifference(sourceA->out(), sourceB->out());
}

std::vector<double> Subtract::out() const
{
    return buffer;
}

void Subtract::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Subtract::children()
{
    return {sourceA.get(),sourceB.get()};
}
/* end Source */
