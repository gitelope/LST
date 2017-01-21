
#include "Constant.h"
#include <iostream>

void Constant::ResetVisitedStatus(){}

Constant::Constant(double value)
:mValue(value)
{}

double Constant::value()
{ return mValue; }

void Constant::SetValue(double value)
{
    mValue = value;
    buffer.assign(buffer.size(),mValue);
}

std::vector<double> Constant::out( long long time )
{ return buffer; }

void Constant::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer,mValue);
}
