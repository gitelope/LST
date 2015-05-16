
#include "ArrayWrapper.h"
#include <iostream>
#include <cassert>

std::vector<double> const & ArrayWrapper::out(){
    assert(outputBuffer.size()!=0);
    
    //to avoid the return of a stale buffer
    if(!alreadyVisited) outputBuffer.clear();
    
    return outputBuffer;
}

void ArrayWrapper::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    outputBuffer.resize(framesPerBuffer);
    alreadyVisited=false;
}

void ArrayWrapper::ResetVisitedStatus(){
    alreadyVisited=false;
}

void ArrayWrapper::LoadArray(float const * arraySource, std::size_t length){
    outputBuffer.resize(length);
    for(std::size_t i = 0; i < length; i++){
        outputBuffer[i] = arraySource[i];
    }
    alreadyVisited=true;
}