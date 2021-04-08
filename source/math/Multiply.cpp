
#include "Multiply.hpp"
#include <cassert>

namespace lst
{

Multiply::Multiply(Source & A, Source & B)
:sourceA(A)
,sourceB(B)
,sampleRate(0)
{}

void Multiply::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    ComputeProduct(sourceA.out(),sourceB.out());
}

std::vector<double> Multiply::out() const
{
    return buffer;
}

void Multiply::ComputeProduct(std::vector<double> const & A, std::vector<double> const & B)
{
    
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & currentProduct : buffer)
    {
        currentProduct = A[i] * B[i];
        i++;
    }
}
void Multiply::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Multiply::children()
{
    return {&sourceA,&sourceB};
}

} // namespace lst
