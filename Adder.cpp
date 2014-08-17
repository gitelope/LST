
#include "Adder.h"

Adder::Adder(SoundSource & A, SoundSource & B, int framesPerBuffer)
{
    mBuffer = std::vector<double>(framesPerBuffer);
    sourceA = &A; sourceB = &B;
    mVisited = false;
}
std::vector<double> const & Adder::fillBuffer(int framesPerBuffer){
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
void Adder::Add(std::vector<double> A, std::vector<double> B){
    for(int i=0; i < mBuffer.size(); i++){
        mBuffer.at(i) = A.at(i) + B.at(i);
    }
}