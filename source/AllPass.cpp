
#include "AllPass.h"
#include <cassert>
#include <iostream>

using std::cout;
using std::endl;

AllPass::AllPass(double delayTime, double gain, SharedSource & inputSignal)
:gain(gain),
sampleRate(0),
alreadyVisited(false),
inputSignal(inputSignal),
combFilter(delayTime,gain,inputSignal)
{
    assert(inputSignal!=nullptr);
}
std::vector<double> const & AllPass::out(){
    if(!alreadyVisited){

        //readin from input
        auto const & input = inputSignal->out();
        assert(buffer.size() == input.size());

        //read in from comb filter
        auto const & combOutput = combFilter.out();
        assert(buffer.size() == combOutput.size());

        //mix samples to buffer
        const double combGain = 1. - gain*gain;
        for(std::size_t i = 0; i<buffer.size(); i++){
            buffer.at(i) = combGain * combOutput.at(i) - gain * input.at(i);
        }

        alreadyVisited = true;
    }
    return buffer;
}
void AllPass::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer);
    ResetHistory();
    inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
    combFilter.PrepareToPlay(sampleRate, framesPerBuffer);
}
void AllPass::ResetVisitedStatus(){
    if(alreadyVisited){
        inputSignal->ResetVisitedStatus();
        combFilter.ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void AllPass::ResetHistory(){
    alreadyVisited=false;
}
