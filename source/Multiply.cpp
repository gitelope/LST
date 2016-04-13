
#include "Multiply.h"
#include <cassert>

Multiply::Multiply(SharedSource & A,
                       SharedSource & B)
:sourceA(A),
sourceB(B),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{
    assert(A != nullptr);
    assert(B != nullptr);
}

std::vector<double> const & Multiply::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        ComputeProduct(sourceA->out(time),sourceB->out(time));
    }
    return buffer;
}
void Multiply::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
    }
}
void Multiply::ComputeProduct(std::vector<double> const & A, std::vector<double> const & B){
    
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & currentProduct : buffer){
        currentProduct = A[i] * B[i];
        i++;
    }
}
void Multiply::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        sourceA->PrepareToPlay(sampleRate, framesPerBuffer);
        sourceB->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
