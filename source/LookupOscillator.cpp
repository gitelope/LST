
#include "LookupOscillator.h"

LookupOscillator::LookupOscillator(double gain, double frequency,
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
std::vector<double> const & LookupOscillator::out(){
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
void LookupOscillator::SetFrequency(double frequency){
    mFrequency=frequency;
}
void LookupOscillator::ResetVisitedStatus(){
    alreadyVisited = false;
}
void LookupOscillator::incrementPhaseASample(){
    mPhase += mPhaseIncrement;
    if(mPhase >= 1) mPhase--;
}
void LookupOscillator::incrementPhase(double increment){
    mPhase += increment;
    if(mPhase >= 1) mPhase--;
}
void LookupOscillator::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    //set sample rate
    buffer.resize(framesPerBuffer);
    //reset history
    //reset visited status
}