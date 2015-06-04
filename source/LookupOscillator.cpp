
#include "LookupOscillator.h"
#include <cassert>

LookupOscillator::LookupOscillator(double gain, double frequency,
               std::shared_ptr<LookupTable> & table)
:mFrameRate(0),
mFrequency(frequency),
mPhase(0),
mPhaseIncrement(0),
gain(gain),
table(table),
alreadyVisited(false)
{
    assert(table!=nullptr);
}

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
void LookupOscillator::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    //mPhase=0;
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
void LookupOscillator::ResetHistory(){
    alreadyVisited=false;
    mPhase=0;
}
void LookupOscillator::SetSampleRate(double newSampleRate){
    if(newSampleRate!=mFrameRate){
        assert(newSampleRate!=0);
        mFrameRate=newSampleRate;
        mPhaseIncrement = mFrequency/mFrameRate;
    }
}