
#include "MonoToStereo.h"
#include <cassert>

MonoToStereo::MonoToStereo( SharedSource & monoSource )
:
source(monoSource)
{}

void MonoToStereo::Render(long long time)
{
    assert(source!=nullptr);
    auto monoBuffer = source->out();
    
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

void MonoToStereo::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    interlacedStereoBuffer.resize(2*framesPerBuffer);
    assert(source != nullptr);
}

std::vector<Source *> MonoToStereo::children()
{
    return {source.get()};
}