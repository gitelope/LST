
#include "Multiplier.h"
#include <cassert>

Multiplier::Multiplier(SharedSource & A,
                       SharedSource & B,
                       std::size_t framesPerBuffer)
:sourceA(A),
sourceB(B),
buffer(framesPerBuffer,0),
alreadyVisited(false)
{}

std::vector<double> const & Multiplier::out(){
    if(!alreadyVisited){
        Multiply(sourceA->out(),sourceB->out());
        alreadyVisited = true;
    }
    return buffer;
}
void Multiplier::ResetVisitedStatus(){
    if(alreadyVisited){
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void Multiplier::Multiply(std::vector<double> const & A, std::vector<double> const & B){
    
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & currentProduct : buffer){
        currentProduct = A[i] * B[i];
        i++;
    }
}
void Multiplier::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    sourceA->PrepareToPlay(sampleRate, framesPerBuffer);
    sourceB->PrepareToPlay(sampleRate, framesPerBuffer);
}
