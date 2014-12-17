
#include "Constant.h"

Constant::Constant(double value, std::size_t framesPerBuffer)
:mBuffer(framesPerBuffer,value)
{}

double Constant::value()
{return mValue;}

std::vector<double> const & Constant::out()
{ return mBuffer; } //values were set at initialization

void Constant::ResetVisitedStatus()
{/*nothing to do*/}
