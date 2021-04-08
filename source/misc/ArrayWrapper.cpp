
#include "ArrayWrapper.hpp"
#include <cassert>

namespace lst
{

void ArrayWrapper::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{}

std::vector<double> ArrayWrapper::out() const
{
    assert(outputBuffer.size()!=0);
    return outputBuffer;
}

void ArrayWrapper::PrepareToPlay(double /*frameRate*/, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}

std::vector<Source *> ArrayWrapper::children()
{
    return {};
}

void ArrayWrapper::LoadArray(float const * arraySource, std::size_t length)
{
    assert( length == outputBuffer.size() );
    for(std::size_t i = 0; i < length; i++)
    {
        outputBuffer[i] = arraySource[i];
    }
}

void ArrayWrapper::LoadArray(double const * arraySource, std::size_t length)
{
    assert( length == outputBuffer.size() );
    for(std::size_t i = 0; i < length; i++)
    {
        outputBuffer[i] = arraySource[i];
    }
}

} // namespace lst
