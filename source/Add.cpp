
#include "Add.h"
#include <cassert>

Add::Add()
:alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

Add::Add(SharedSource & A, SharedSource & B)
:sourceA(A),
sourceB(B),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

void Add::SetInputs(SharedSource & A, SharedSource & B){
    assert(A != nullptr); sourceA=A;
    assert(B != nullptr); sourceB=B;
}
void Add::ComputeSum(std::vector<double> const & A, std::vector<double> const & B){
    assert(A.size()>=buffer.size());
    assert(B.size()>=buffer.size());
    
    int i=0;
    for(auto & current : buffer){
        current = A[i] + B[i];
        i++;
    }
}

/* Source ABC */
std::vector<double> const & Add::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(sourceA!=nullptr);
        assert(sourceB!=nullptr);
        ComputeSum(sourceA->out(time),sourceB->out(time));
    }
    return buffer;
}
void Add::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
    }
}
void Add::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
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
