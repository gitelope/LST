
#include "AllPass.h"
#include <cassert>
#include <iostream>

using std::cout;
using std::endl;

AllPass::AllPass(double delayTime, double gain, SharedSource & inputSignal)
:gain(gain),
sampleRate(0),
alreadyVisited(false),
prepared(false),
inputSignal(inputSignal),
combFilter(delayTime,gain,inputSignal)
{
    assert(inputSignal!=nullptr);
}
std::vector<double> const & AllPass::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        //readin from input
        auto const & input = inputSignal->out( time );
        assert(buffer.size() == input.size());

        //read in from comb filter
        auto const & combOutput = combFilter.out( time );
        assert(buffer.size() == combOutput.size());

        //mix samples to buffer
        const double combGain = 1. - gain*gain;
        for(std::size_t i = 0; i<buffer.size(); i++){
            //this could be replaced with two Gains and an Add. It would greatly simplify this whole method. I mostly did this because LST couldn't handle feedback.
            buffer.at(i) = combGain * combOutput.at(i) - gain * input.at(i);
        }
    }
    return buffer;
}
void AllPass::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        ResetHistory();
        inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
        combFilter.PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void AllPass::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        inputSignal->ResetVisitedStatus();
        combFilter.ResetVisitedStatus();
    }
}
void AllPass::ResetHistory(){
    alreadyVisited=false;
}
