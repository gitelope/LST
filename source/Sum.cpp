
#include "Sum.h"
#include <cassert>

Sum::Sum()
:alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

Sum::Sum(SharedSource & A, SharedSource & B)
:sourceA(A),
sourceB(B),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

void Sum::SetInputs(SharedSource & A, SharedSource & B){
    assert(A != nullptr); sourceA=A;
    assert(B != nullptr); sourceB=B;
}
void Sum::Add(std::vector<double> const & A, std::vector<double> const & B){
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer){
        current = A[i] + B[i];
        i++;
    }
}

/* Source ABC */
std::vector<double> const & Sum::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(sourceA!=nullptr);
        assert(sourceB!=nullptr);
        Add(sourceA->out(),sourceB->out());
    }
    return buffer;
}
void Sum::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
    }
}
void Sum::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited=false;
        prepared = true;
        
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        sourceA->PrepareToPlay(sampleRate, framesPerBuffer);
        sourceB->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
/* end Source */
