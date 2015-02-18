
#include "Constant.h"

Constant::Constant(double value, std::size_t framesPerBuffer)
:buffer(framesPerBuffer,value)
{}

double Constant::value()
{return mValue;}

std::vector<double> const & Constant::out()
{ return buffer; } //values were set at initialization

void Constant::ResetVisitedStatus()
{/*nothing to do*/}
