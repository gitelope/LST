
#include "Subtract.h"
#include <cassert>

Subtract::Subtract()
:alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

Subtract::Subtract(SharedSource & A, SharedSource & B)
:sourceA(A),
sourceB(B),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

void Subtract::SetInputs(SharedSource & A, SharedSource & B){
    assert(A != nullptr); sourceA = A;
    assert(B != nullptr); sourceB = B;
}

void Subtract::ComputeDifference(std::vector<double> const & A, std::vector<double> const & B){
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer){
        current = A[i] - B[i];
        i++;
    }
}

/* Source ABC */
std::vector<double> const & Subtract::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(sourceA!=nullptr);
        assert(sourceB!=nullptr);
        ComputeDifference(sourceA->out(time),sourceB->out(time));
    }
    return buffer;
}

void Subtract::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
    }
}

void Subtract::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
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
