
#include "Sine.hpp"
#include <cassert>
#include <cmath>

Sine::Sine(SharedSource & input)
:
input(input)
{}

//Source interface
void Sine::Render(long long time)
{
    auto const & inputSignal = input->out();
    assert(buffer.size()>0);
    auto inputIterator = inputSignal.begin();
    for(auto & eachSample : buffer)
    {
        eachSample = sin(*inputIterator++);
    }
}
std::vector<double> Sine::out() const
{
    return buffer;
}
void Sine::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}
std::vector<Source *> Sine::children()
{
    return {input.get()};
}
//end Source

//void SetInput(SharedSource & inputSignal);