
#include "Loscil.h"

Loscil::Loscil(double volume, double frequency,
               double frameRate, int framesPerBuffer,
               std::shared_ptr<LookupTable> & table)
:mTable(table),
mBuffer(framesPerBuffer,0)
{
    mVolume = volume;
    mFrequency = frequency;
    mFrameRate = frameRate;
    mPhaseIncrement = mFrequency/mFrameRate;
    mPhase = 0;
    mVisited=false;
}
std::vector<double> const & Loscil::fillBuffer(size_t frames){
    if(!mVisited){
        for(size_t i=0; i<frames; i++){
            mBuffer.at(i)=mVolume*mTable->amplitudeViaPhase(mPhase);
            incrementPhaseASample();
        }
        mVisited=true;
    }
    
    //would it be better to increment phase all at once here?
    return mBuffer;
}
void Loscil::SetFrequency(double frequency){
    mFrequency=frequency;
}
void Loscil::ResetVisitedStatus(){
    mVisited = false;
}
void Loscil::incrementPhaseASample(){
    mPhase += mPhaseIncrement;
    if(mPhase >= 1) mPhase--;
}
void Loscil::incrementPhase(double increment){
    mPhase += increment;
    if(mPhase >= 1) mPhase--;
}