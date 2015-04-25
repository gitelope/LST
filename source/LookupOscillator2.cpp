
#include "LookupOscillator2.h"

LookupOscillator2::LookupOscillator2
(double gain, SharedSource & freq,
double frameRate, std::size_t framesPerBuffer,
std::shared_ptr<LookupTable> & table)
:gain(gain),
freqSource(freq),
frameRate(frameRate),
phase(0),
table(table),
buffer(framesPerBuffer,0),
alreadyVisited(false)
{}

std::vector<double> const & LookupOscillator2::out(){
    if(!alreadyVisited){
        LookupBuffer(freqSource->out());
        alreadyVisited = true;
    }
    return buffer;
}
void LookupOscillator2::ResetVisitedStatus(){
    if(alreadyVisited){
        freqSource->ResetVisitedStatus();
        alreadyVisited=false;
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
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    //phase=0;
}
void LookupOscillator2::SetSampleRate(double newSampleRate){
    if(newSampleRate!=frameRate){ frameRate=newSampleRate; }
}
void LookupOscillator2::ResetHistory(){
    alreadyVisited=false;
    phase=0;
}