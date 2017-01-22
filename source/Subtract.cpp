
#include "Subtract.h"
#include <cassert>

void Subtract::ResetVisitedStatus(){}

Subtract::Subtract()
:
currentTimeInSamples(-1),
prepared(false),
sampleRate(0)
{}

Subtract::Subtract(SharedSource & A, SharedSource & B)
:
sourceA(A),
sourceB(B),
currentTimeInSamples(-1),
prepared(false),
sampleRate(0)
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
std::vector<double> Subtract::out( long long time )
{
    assert(prepared);
    if(time > currentTimeInSamples)
    {
        currentTimeInSamples = time;
        prepared = false;
        assert(sourceA!=nullptr);
        assert(sourceB!=nullptr);
        ComputeDifference(sourceA->out(time),sourceB->out(time));
    }
    return buffer;
}

void Subtract::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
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
/* end Source */
