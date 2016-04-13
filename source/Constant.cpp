
#include "Constant.h"
#include <iostream>

Constant::Constant(double value)
:mValue(value)
{}

double Constant::value()
{return mValue;}

void Constant::SetValue(double value){
    mValue = value;
    buffer.assign(buffer.size(),mValue);
}

std::vector<double> const & Constant::out( unsigned long long int time )
{ return buffer; } //values were set at initialization

void Constant::ResetVisitedStatus()
{/*nothing to do*/}

void Constant::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer,mValue);
}
