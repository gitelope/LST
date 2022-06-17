
#include "Constant.hpp"

namespace lst
{

Constant::Constant(double value)
:mValue(value)
{}

double Constant::value() const
{ return mValue; }

void Constant::Render (long long /*time*/, size_t /*samplesRequested*/)
{}

std::vector<double> Constant::out() const
{ return buffer; }

void Constant::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.assign (framesPerBuffer, mValue);
}

std::vector<Source *> Constant::children()
{
    return {};
}

} // namespace lst
