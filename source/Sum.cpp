
#include "Sum.h"
#include <cassert>

Sum::Sum(SharedSource & A,
             SharedSource & B,
             std::size_t framesPerBuffer)
:sourceA(A),
sourceB(B),
buffer(framesPerBuffer),
alreadyVisited(false)
{}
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
        assert(sourceA!=nullptr);
        assert(sourceB!=nullptr);
        Add(sourceA->out(),sourceB->out());
        alreadyVisited = true;
    }
    return buffer;
}
void Sum::ResetVisitedStatus(){
    if(alreadyVisited){
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void Sum::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    sourceA->PrepareToPlay(sampleRate, framesPerBuffer);
    sourceB->PrepareToPlay(sampleRate, framesPerBuffer);
}
/* end Source */
