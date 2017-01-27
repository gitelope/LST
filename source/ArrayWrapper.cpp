
#include "ArrayWrapper.h"
#include <iostream>
#include <cassert>

void ArrayWrapper::ResetVisitedStatus(){}

std::vector<double> ArrayWrapper::out( long long time )
{
    assert(outputBuffer.size()!=0);
    return outputBuffer;
}

void ArrayWrapper::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}

void ArrayWrapper::LoadArray(float const * arraySource, std::size_t length)
{
    assert( length == outputBuffer.size() );
    for(std::size_t i = 0; i < length; i++)
    {
        outputBuffer[i] = arraySource[i];
    }
}