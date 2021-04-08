
#include "MonoToStereo.hpp"
#include <cassert>

namespace lst
{
    
MonoToStereo::MonoToStereo( Source & monoSource )
:source(monoSource)
{}

void MonoToStereo::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    auto monoBuffer = source.out();
    
    int i=0;
    for(auto const & eachSample : monoBuffer)
    {
        interlacedStereoBuffer[2*i+1]
        = interlacedStereoBuffer[2*i]
        = eachSample;
        ++i;
    }
}

std::vector<double> MonoToStereo::out() const
{
    return interlacedStereoBuffer;
}

void MonoToStereo::PrepareToPlay(double /*sampleRate*/, std::size_t framesPerBuffer)
{
    interlacedStereoBuffer.resize(2*framesPerBuffer);
}

std::vector<Source *> MonoToStereo::children()
{
    return {&source};
}

} // namespace lst
