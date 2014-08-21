
#include "Adder.h"
#include <cassert>

Adder::Adder(SoundSource & A, SoundSource & B, int framesPerBuffer)
{
    mBuffer = std::vector<double>(framesPerBuffer);
    sourceA = &A; sourceB = &B;
    mVisited = false;
}
std::vector<double> const & Adder::fillBuffer(int framesPerBuffer){
    if(!mVisited){
        Add(sourceA->fillBuffer(framesPerBuffer),sourceB->fillBuffer(framesPerBuffer));
        mVisited = true;
    }
    return mBuffer;
}
void Adder::ResetVisitedStatus(){
    if(mVisited){
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
        mVisited=false;
    }
}
void Adder::Add(std::vector<double> const & A, std::vector<double> const & B){
    assert(A.size()>=mBuffer.size());
    assert(B.size()>=mBuffer.size());
    
    int i=0;
    for(auto & current : mBuffer){
        current = A[i] + B[i];
        i++;
    }
}