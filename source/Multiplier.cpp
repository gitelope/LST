
#include "Multiplier.h"
#include <cassert>

Multiplier::Multiplier(SharedSource & A,
                       SharedSource & B)
:sourceA(A),
sourceB(B),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

std::vector<double> const & Multiplier::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        Multiply(sourceA->out(),sourceB->out());
    }
    return buffer;
}
void Multiplier::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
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
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        sourceA->PrepareToPlay(sampleRate, framesPerBuffer);
        sourceB->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
