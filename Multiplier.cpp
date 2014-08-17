
#include "Multiplier.h"

Multiplier::Multiplier(SoundSource * A, SoundSource * B, int framesPerBuffer)
{
    mBuffer = std::vector<double>(framesPerBuffer,0);
    sourceA = A; sourceB = B;
    mVisited=false;
}
std::vector<double> const & Multiplier::fillBuffer(int framesPerBuffer)
{
    if(!mVisited){
        Multiply(sourceA->fillBuffer(framesPerBuffer),sourceB->fillBuffer(framesPerBuffer));
        mVisited = true;
    }
    return mBuffer;
}
void Multiplier::ResetVisitedStatus(){
    if(mVisited){
        sourceA->ResetVisitedStatus();
        sourceB->ResetVisitedStatus();
        mVisited=false;
    }
}
void Multiplier::Multiply(std::vector<double> const & A, std::vector<double> const & B){
    for(int i=0; i < mBuffer.size(); i++){
        mBuffer.at(i) = A.at(i) * B.at(i);
    }
}
