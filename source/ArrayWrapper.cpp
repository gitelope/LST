
#include "ArrayWrapper.h"
#include <iostream>
#include <cassert>

ArrayWrapper::ArrayWrapper()
//:outputBuffer(256) //is this a good choice for length?
{
    std::cout << "outputBuffer.size: " << outputBuffer.size() << std::endl;
}

std::vector<double> const & ArrayWrapper::out(){
    //to avoid the return of a stale buffer
    assert(outputBuffer.size()!=0);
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
        outputBuffer.at(i) = *(arraySource+i);
    }
    alreadyVisited=true;
}