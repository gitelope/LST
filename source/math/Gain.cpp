
#include "Gain.hpp"
#include <cassert>

namespace lst
{

Gain::Gain(double gain, Source & input)
:input(input)
,gain(gain)
{}

void Gain::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    auto const & inputSignal = input.out();
    assert(buffer.size()>0);
    assert(inputSignal.size()>0);
    auto inputIterator = inputSignal.begin();
    for(auto & eachSample : buffer){
        eachSample = gain * *inputIterator++;
    }
}

std::vector<double> Gain::out() const
{
    return buffer;
}

void Gain::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Gain::children()
{
    return {&input};
}

} // namespace lst
