
#include "Gain.h"
#include <cassert>

Gain::Gain(double gain)
:gain(gain),
alreadyVisited(false),
prepared(false)
{}

Gain::Gain(double gain, SharedSource & input)
:input(input),
gain(gain),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> const & Gain::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        auto const & inputSignal = input->out();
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
    alreadyVisited = false;
    prepared = true;
    buffer.resize(framesPerBuffer);
    input->PrepareToPlay(sampleRate, framesPerBuffer);
}

void Gain::SetGain(double newGain){
    gain = newGain;
}

void Gain::SetInput(SharedSource & newInput){
    assert(newInput != nullptr);
    input = newInput;
}