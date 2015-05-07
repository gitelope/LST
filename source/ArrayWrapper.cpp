
#include "ArrayWrapper.h"

void ArrayWrapper::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    outputBuffer.resize(framesPerBuffer);
}

void ArrayWrapper::ResetVisitedStatus(){
    //nothing to do
}

std::vector<double> const & ArrayWrapper::out(){
    return outputBuffer;
}

void ArrayWrapper::LoadArray(float * arraySource, std::size_t length){
    outputBuffer.resize(length);
    for(std::size_t i = 0; i < length; i++){
        outputBuffer[i] = arraySource[i];
    }
}