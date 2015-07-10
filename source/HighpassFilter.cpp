
#include "HighpassFilter.h"
#include <cmath>
#include <cassert>

HighpassFilter::HighpassFilter(double cutoffFrequency, double gain, SharedSource & inputSignal)
:gain(gain),
RC(1.0/(2.0*M_PI*cutoffFrequency)),
alpha(0),
sampleRate(0),
inputSignal(inputSignal),
lastSamplesSet(false),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> const & HighpassFilter::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(inputSignal != nullptr);
        filter(inputSignal->out());
    }
    return buffer;
}
void HighpassFilter::filter(std::vector<double> const & input){
    
    assert(input.size()>0);

    const std::size_t length = buffer.size();

    //adjust the next line:
    if(lastSamplesSet) buffer.at(0) =  alpha * (lastOutputSample + gain*input.at(0) - lastInputSample);
    else buffer.at(0) = gain*input.at(0);
    
    //y[i] := α * (y[i-1] + x[i] - x[i-1])
    for(std::size_t i=1; i < length; i++){
        buffer.at(i) =  alpha * (buffer.at(i-1) + gain*input.at(i) - gain*input.at(i-1));
    }
    lastInputSample = gain*input.at(length-1);
    lastOutputSample = buffer.at(length-1);
    lastSamplesSet=true;
}
void HighpassFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        inputSignal->ResetVisitedStatus();
    }
}
void HighpassFilter::SetSampleRate(double sampleRate){
    const double samplePeriod = 1.0/sampleRate;
    alpha = samplePeriod/(samplePeriod + RC);
    this->sampleRate = sampleRate;
}
void HighpassFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        
        prepared = true;
        alreadyVisited = false;
        
        SetSampleRate(sampleRate);
        buffer.resize(framesPerBuffer);
        
        //clear history
        lastSamplesSet = false;
        lastOutputSample = 0; //is this necessary?
        lastInputSample = 0;
        
        inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
