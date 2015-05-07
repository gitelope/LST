
#include "ArrayWrapper.h"

ArrayWrapper::ArrayWrapper()
:alreadyVisited(false)
{}

void ArrayWrapper::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    //nothing to do
    //set alreadyVisited to some value?
}

void ArrayWrapper::ResetVisitedStatus(){
    alreadyVisited=false;
}

std::vector<double> const & ArrayWrapper::out(){
    if(!alreadyVisited && arraySource!=nullptr){
        for(std::size_t i = 0; i < sourceLength; i++){
            outputBuffer[i] = arraySource[i];
        }
        alreadyVisited=true;
    }
    return outputBuffer;
}

void ArrayWrapper::RegisterArray(float * source, std::size_t length){
    arraySource=source;
    sourceLength=length;
}