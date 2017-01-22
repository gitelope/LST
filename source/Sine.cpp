
#include "Sine.hpp"
#include <cassert>
#include <cmath>

void Sine::ResetVisitedStatus(){}

Sine::Sine(SharedSource & input)
:
input(input),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false)
{}

//Source interface
std::vector<double> Sine::out(long long time)
{
    assert(prepared);
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        auto const & inputSignal = input->out(time);
        assert(buffer.size()>0);
        auto inputIterator = inputSignal.begin();
        for(auto & eachSample : buffer)
        {
            eachSample = sin(*inputIterator++);
        }
    }
    return buffer;
}
void Sine::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        input->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
//end Source

//void SetInput(SharedSource & inputSignal);