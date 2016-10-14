
#include "SquareRoot.hpp"
#include <cassert>
#include <cmath>

//SquareRoot();

SquareRoot::SquareRoot(SharedSource & input)
:input(input),
sampleRate(0),
alreadyVisited(false),
prepared(false)
{}

//Source interface
std::vector<double> SquareRoot::out(unsigned long long int time)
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
            eachSample = sqrt(*inputIterator++);
        }
    }
    return buffer;
}
void SquareRoot::ResetVisitedStatus()
{
    if(alreadyVisited)
    {
        alreadyVisited = false;
        input->ResetVisitedStatus();
    }
}
void SquareRoot::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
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