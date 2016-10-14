
#include "Gain.h"
#include <cassert>

Gain::Gain(double gain)
:gain(gain),
sampleRate(0),
alreadyVisited(false),
prepared(false)
{}

Gain::Gain(double gain, SharedSource & input)
:input(input),
gain(gain),
sampleRate(0),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> Gain::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        auto const & inputSignal = input->out(time);
        assert(buffer.size()>0);
        auto inputIterator = inputSignal.begin();
        for(auto & eachSample : buffer){
            eachSample = gain * *inputIterator++;
        }
    }
    return buffer;
}
void Gain::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        input->ResetVisitedStatus();
    }
}
void Gain::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        input->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}

void Gain::SetGain(double newGain){
    gain = newGain;
}

void Gain::SetInput(SharedSource & newInput){
    assert(newInput != nullptr);
    input = newInput;
}