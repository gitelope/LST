
#include "Loscil.h"

Loscil::Loscil(double gain, double frequency,
               double frameRate, std::size_t framesPerBuffer,
               std::shared_ptr<LookupTable> & table)
:gain(gain),
table(table),
buffer(framesPerBuffer,0)
{
    mFrequency = frequency;
    mFrameRate = frameRate;
    mPhaseIncrement = mFrequency/mFrameRate;
    alreadyVisited=false;
}
std::vector<double> const & Loscil::out(){
    if(!alreadyVisited){
        for(auto & eachSample : buffer){
            eachSample=gain*table->amplitudeViaPhase(mPhase);
            incrementPhaseASample();
        }
        alreadyVisited=true;
    }
    //would it be better to increment phase all at once here?
    return buffer;
}
void Loscil::SetFrequency(double frequency){
    mFrequency=frequency;
}
void Loscil::ResetVisitedStatus(){
    alreadyVisited = false;
}
void Loscil::incrementPhaseASample(){
    mPhase += mPhaseIncrement;
    if(mPhase >= 1) mPhase--;
}
void Loscil::incrementPhase(double increment){
    mPhase += increment;
    if(mPhase >= 1) mPhase--;
}