
#include "Sine.hpp"
#include <cassert>
#include <cmath>

//Sine();

Sine::Sine(SharedSource & input)
:input(input),
sampleRate(0),
alreadyVisited(false),
prepared(false)
{}

//Source interface
std::vector<double> Sine::out(unsigned long long int time)
{
    if(!alreadyVisited)
    {
        alreadyVisited = true;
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
void Sine::ResetVisitedStatus()
{
    if(alreadyVisited)
    {
        alreadyVisited = false;
        input->ResetVisitedStatus();
    }
}
void Sine::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        input->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
//end Source

//void SetInput(SharedSource & inputSignal);