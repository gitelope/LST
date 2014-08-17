
#include "Constant.h"


Constant::Constant(double value, int framesPerBuffer){
    mBuffer = std::vector<double>(framesPerBuffer,value);
}
std::vector<double> const & Constant::fillBuffer(int frames){
    return mBuffer; //values were set at initialization
}

double Constant::value(){return mValue;}
void Constant::ResetVisitedStatus(){/*nothing to do*/}