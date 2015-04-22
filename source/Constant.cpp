
#include "Constant.h"
#include <iostream>

Constant::Constant(double value, std::size_t framesPerBuffer)
:mValue(value),
buffer(framesPerBuffer,mValue)
{}

double Constant::value()
{return mValue;}

std::vector<double> const & Constant::out()
{ return buffer; } //values were set at initialization

void Constant::ResetVisitedStatus()
{/*nothing to do*/}

void Constant::SetFramesPerBuffer(std::size_t newFPB){
    if(newFPB != buffer.size()){
        buffer.resize(newFPB,mValue);
    }
}
