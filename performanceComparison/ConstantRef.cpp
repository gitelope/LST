
#include "ConstantRef.hpp"
#include <iostream>

ConstantRef::ConstantRef (double value)
:mValue (value)
{}

double ConstantRef::value()
{
    return mValue;
}

void ConstantRef::SetValue (double value)
{
    mValue = value;
    buffer.assign(buffer.size(),mValue);
}

std::vector<double> const & ConstantRef::out (long long /*time*/)
{
    return buffer;
}

void ConstantRef::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize (framesPerBuffer, mValue);
}
