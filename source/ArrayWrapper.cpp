
#include "ArrayWrapper.h"
#include <iostream>
#include <cassert>

ArrayWrapper::ArrayWrapper()
:alreadyVisited(false)
{}

std::vector<double> const & ArrayWrapper::out( unsigned long long int time ){
    assert(outputBuffer.size()!=0);
    
    //to avoid the return of a stale buffer
    if(!alreadyVisited) outputBuffer.clear();
    
    return outputBuffer;
}

void ArrayWrapper::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    alreadyVisited = false;
    outputBuffer.resize(framesPerBuffer);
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