
#include "Loscil2.h"

Loscil2::Loscil2(double gain,
                 std::shared_ptr<SoundSource> & freq,
                 double frameRate, std::size_t framesPerBuffer,
                 std::shared_ptr<LookupTable> & table)
:gain(gain),
freqSource(freq),
frameRate(frameRate),
table(table),
buffer(framesPerBuffer,0)
{}
std::vector<double> const & Loscil2::out(){
    if(!alreadyVisited){
        LookupBuffer(freqSource->out());
        alreadyVisited = true;
    }
    return buffer;
}
void Loscil2::ResetVisitedStatus(){
    if(alreadyVisited){
        freqSource->ResetVisitedStatus();
        alreadyVisited=false;
    }
}

void Loscil2::LookupBuffer(std::vector<double> const & freq){
    for(std::size_t i=0; i<buffer.size(); i++){
        buffer.at(i)=gain*table->amplitudeViaPhase(phase);
        frequency=freq.at(i);
        incrementPhaseASample();
    }
    //would it be better to increment phase all at once?
}

void Loscil2::incrementPhaseASample(){
    phaseIncrement = frequency/frameRate;
    phase += phaseIncrement;
    if(phase >= 1) phase--;
}
void Loscil2::incrementPhase(double increment){
    phase += increment;
    if(phase >= 1) phase--;
}