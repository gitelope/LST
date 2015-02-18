
#include "Adder.h"
#include <cassert>

Adder::Adder(std::shared_ptr<SoundSource> & A,
             std::shared_ptr<SoundSource> & B,
             std::size_t framesPerBuffer)
:sourceA(A),
sourceB(B),
buffer(framesPerBuffer),
alreadyVisited(false)
{}

std::vector<double> const & Adder::out(){
    if(!alreadyVisited){
        Add(sourceA->out(),sourceB->out());
        alreadyVisited = true;
    }
    return buffer;
}
void Adder::ResetVisitedStatus(){
    if(alreadyVisited){
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void Adder::Add(std::vector<double> const & A, std::vector<double> const & B){
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer){
        current = A[i] + B[i];
        i++;
    }
}