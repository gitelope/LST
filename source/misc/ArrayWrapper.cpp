
#include "ArrayWrapper.hpp"
#include <cassert>

namespace lst
{

void ArrayWrapper::Render (long long /*time*/, size_t /*samplesRequested*/)
{}

std::vector<double> ArrayWrapper::out() const
{
    return outputBuffer;
}

void ArrayWrapper::PrepareToPlay (double /*frameRate*/, std::size_t framesPerBuffer)
{
    outputBuffer.resize (framesPerBuffer);
}

std::vector<Source *> ArrayWrapper::children()
{
    return {};
}

} // namespace lst
