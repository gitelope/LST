
#include "Adder.h"
#include <cassert>

Adder::Adder(std::shared_ptr<SoundSource> & A,
             std::shared_ptr<SoundSource> & B,
             int framesPerBuffer)
:sourceA(A),
sourceB(B),
mBuffer(framesPerBuffer),
mVisited(false)
{}

std::vector<double> const & Adder::fillBuffer(size_t framesPerBuffer){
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