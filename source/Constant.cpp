
#include "Constant.h"
#include <iostream>

Constant::Constant(double value)
:mValue(value)
{}

double Constant::value() const
{ return mValue; }

void Constant::SetValue(double value)
{
    mValue = value;
    buffer.assign(buffer.size(),mValue);
}

void Constant::Render(long long time)
{}

std::vector<double> Constant::out() const
{ return buffer; }

void Constant::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer,mValue);
}

std::vector<Source *> Constant::children()
{
    return {};
}