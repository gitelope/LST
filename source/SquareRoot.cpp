
#include "SquareRoot.hpp"
#include <cassert>
#include <cmath>

SquareRoot::SquareRoot(SharedSource & input)
:
input(input),
sampleRate(0)
{}

//Source interface
void SquareRoot::Render(long long time)
{
    auto const & inputSignal = input->out();
    assert(buffer.size()>0);
    auto inputIterator = inputSignal.begin();
    for(auto & eachSample : buffer)
    {
        eachSample = sqrt(*inputIterator++);
    }
}
std::vector<double> SquareRoot::out() const
{
    return buffer;
}
void SquareRoot::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}
//end Source
