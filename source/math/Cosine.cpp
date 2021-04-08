
#include "Cosine.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

Cosine::Cosine(Source & input)
:input(input)
,sampleRate(0)
{}

// Source interface
void Cosine::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    auto const & inputSignal = input.out();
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
    return {&input};
}
// end Source

} // namespace lst
