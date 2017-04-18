
#include "Cosine.hpp"
#include <cassert>
#include <cmath>

Cosine::Cosine(SharedSource & input)
:input(input),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false)
{
    assert(input != nullptr);
}

//Source interface

void Cosine::Render(long long time)
{
    auto const & inputSignal = input->out();
    assert(buffer.size()>0);
    auto inputIterator = inputSignal.begin();
    for(auto & eachSample : buffer)
    {
        eachSample = cos(*inputIterator++);
    }
}

std::vector<double> Cosine::out() const
{
    return buffer;
}

void Cosine::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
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