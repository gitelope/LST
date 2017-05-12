
#include "SquareRoot.hpp"
#include <cassert>
#include <cmath>

SquareRoot::SquareRoot(SharedSource & input)
:input(input)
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
    buffer.resize(framesPerBuffer);
}
std::vector<Source *> SquareRoot::children()
{
    return {input.get()};
}
//end Source
