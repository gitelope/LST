
#include "Multiplier.h"
#include <cassert>

Multiplier::Multiplier(std::shared_ptr<SoundSource> & A,
                       std::shared_ptr<SoundSource> & B,
                       int framesPerBuffer)
:sourceA(A),
sourceB(B),
mBuffer(framesPerBuffer,0),
mVisited(false)
{}

std::vector<double> const & Multiplier::fillBuffer(size_t framesPerBuffer)
{
    if(!mVisited){
        Multiply(sourceA->fillBuffer(framesPerBuffer),sourceB->fillBuffer(framesPerBuffer));
        mVisited = true;
    }
    return mBuffer;
}
void Multiplier::ResetVisitedStatus(){
    if(mVisited){
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
        mVisited=false;
    }
}
void Multiplier::Multiply(std::vector<double> const & A, std::vector<double> const & B){
    
    assert(A.size()>=mBuffer.size());
    assert(B.size()>=mBuffer.size());
    
    int i=0;
    for(auto & currentProduct : mBuffer){
        currentProduct = A[i] * B[i];
        i++;
    }
}