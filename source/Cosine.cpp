
#include "Cosine.hpp"
#include <cassert>
#include <cmath>

Cosine::Cosine(SharedSource & input)
:input(input),
sampleRate(0)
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
        eachSample = cos(*inputIterator++); // replace with table lookup
    }
}

std::vector<double> Cosine::out() const
{
    return buffer;
}

void Cosine::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Cosine::children()
{
    return {input.get()};
}
//end Source

//void SetInput(SharedSource & inputSignal);