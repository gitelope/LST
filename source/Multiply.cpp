
#include "Multiply.h"
#include <cassert>

void Multiply::ResetVisitedStatus(){}

Multiply::Multiply(SharedSource & A,
                       SharedSource & B)
:sourceA(A),
sourceB(B),
currentTimeInSamples(-1),
prepared(false),
sampleRate(0)
{
    assert(A != nullptr);
    assert(B != nullptr);
}

std::vector<double> Multiply::out( long long time )
{
    assert(prepared);
    if(time > currentTimeInSamples)
    {
        currentTimeInSamples = time;
        prepared = false;
        ComputeProduct(sourceA->out(time),sourceB->out(time));
    }
    return buffer;
}

void Multiply::ComputeProduct(std::vector<double> const & A, std::vector<double> const & B){
    
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & currentProduct : buffer){
        currentProduct = A[i] * B[i];
        i++;
    }
}
void Multiply::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        sourceA->PrepareToPlay(sampleRate, framesPerBuffer);
        sourceB->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
