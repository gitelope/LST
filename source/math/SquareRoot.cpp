
#include "SquareRoot.hpp"
#include <cassert>
#include <cmath>

namespace lst
{

SquareRoot::SquareRoot(Source & input)
:input(input)
{}

// Source interface
void SquareRoot::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    auto const & inputSignal = input.out();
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
void SquareRoot::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}
std::vector<Source *> SquareRoot::children()
{
    return {&input};
}
// end Source

} // namespace lst
