
#include "Constant.h"


Constant::Constant(double value, int framesPerBuffer)
:mBuffer(framesPerBuffer,value)
{}

double Constant::value()
{return mValue;}

std::vector<double> const & Constant::fillBuffer(int frames)
{ return mBuffer; } //values were set at initialization

void Constant::ResetVisitedStatus()
{/*nothing to do*/}
