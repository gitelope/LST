
#include "LookupOscillator2.h"
#include <cassert>

LookupOscillator2::LookupOscillator2
(double gain, SharedSource & freq,
SharedLookupTable & table)
:gain(gain),
frameRate(0),
phase(0),
freqSource(freq),
table(table),
alreadyVisited(false),
prepared(false)
{
    assert(freq!=nullptr);
    assert(table!=nullptr);
}

std::vector<double> const & LookupOscillator2::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        LookupBuffer( freqSource->out( time ) );
    }
    return buffer;
}
void LookupOscillator2::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        freqSource->ResetVisitedStatus();
    }
}

void LookupOscillator2::LookupBuffer(std::vector<double> const & freq){
    for(std::size_t i=0; i<buffer.size(); i++){
        buffer.at(i)=gain*table->amplitudeViaPhase(phase);
        incrementPhaseASample(freq.at(i));
    }
    //would it be better to increment phase all at once?
}

void LookupOscillator2::incrementPhaseASample(double frequency){
    phase += frequency/frameRate;
    if(phase >= 1) phase--;
}
void LookupOscillator2::incrementPhase(double increment){
    phase += increment;
    if(phase >= 1) phase--;
}
void LookupOscillator2::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != frameRate || framesPerBuffer != buffer.size()){
        prepared = true;
        alreadyVisited = false;
        SetSampleRate(sampleRate);
        buffer.resize(framesPerBuffer);
        freqSource->PrepareToPlay(sampleRate, framesPerBuffer);
        //phase=0;
    }
}
void LookupOscillator2::SetSampleRate(double newSampleRate){
    frameRate = newSampleRate;
}
void LookupOscillator2::ResetHistory(){
    alreadyVisited=false;
    phase=0;
}