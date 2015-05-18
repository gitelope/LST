
#include "LookupOscillator.h"
#include <cassert>

LookupOscillator::LookupOscillator(double gain, double frequency,
               double frameRate, std::size_t framesPerBuffer,
               std::shared_ptr<LookupTable> & table)
:mFrameRate(frameRate),
mFrequency(frequency),
mPhase(0),
mPhaseIncrement(mFrequency/mFrameRate),
gain(gain),
table(table),
buffer(framesPerBuffer,0),
alreadyVisited(false)
{}

std::vector<double> const & LookupOscillator::out(){
    if(!alreadyVisited){
        assert(table!=nullptr);
        assert(buffer.size()!=0);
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
    mPhaseIncrement = mFrequency/mFrameRate;
}
void LookupOscillator::SetGain(double gain){
    this->gain=gain;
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
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    //mPhase=0;
 }
void LookupOscillator::ResetHistory(){
    alreadyVisited=false;
    mPhase=0;
}
void LookupOscillator::SetSampleRate(double newSampleRate){
    if(newSampleRate!=mFrameRate){
        mFrameRate=newSampleRate;
        mPhaseIncrement = mFrequency/mFrameRate;
    }
}