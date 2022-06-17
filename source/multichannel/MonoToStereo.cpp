
#include "MonoToStereo.hpp"
#include <cassert>

namespace lst
{
    
MonoToStereo::MonoToStereo (Source & monoSource)
:source (monoSource)
{}

void MonoToStereo::Render (long long /*time*/, size_t samplesRequested)
{
    const auto monoBuffer = source.out();
    assert (samplesRequested <= monoBuffer.size());

    for (size_t i=0; i < samplesRequested; ++i)
    {
        interleavedStereoBuffer[2*i+1]
        = interleavedStereoBuffer[2*i]
        = monoBuffer[i];
    }
}

std::vector<double> MonoToStereo::out() const
{
    return interleavedStereoBuffer;
}

void MonoToStereo::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    interleavedStereoBuffer.assign (2 * framesPerBuffer, 0);
}

std::vector<Source *> MonoToStereo::children()
{
    return {&source};
}

} // namespace lst
