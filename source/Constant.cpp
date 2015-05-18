
#include "Constant.h"
#include <iostream>

Constant::Constant(double value, std::size_t framesPerBuffer)
:mValue(value),
buffer(framesPerBuffer,mValue)
{}

double Constant::value()
{return mValue;}

void Constant::SetValue(double value){
    buffer.assign(buffer.size(),value);
}

std::vector<double> const & Constant::out()
{ return buffer; } //values were set at initialization

void Constant::ResetVisitedStatus()
{/*nothing to do*/}

void Constant::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer,mValue);
}
