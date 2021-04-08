
#include "Subtract.hpp"
#include <cassert>

namespace lst
{

Subtract::Subtract(Source & A, Source & B)
:sourceA(A)
,sourceB(B)
{}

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

// Source interface
void Subtract::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    ComputeDifference(sourceA.out(), sourceB.out());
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
    return {&sourceA,&sourceB};
}
// end Source

} // namespace lst
