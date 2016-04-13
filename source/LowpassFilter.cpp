
#include "LowpassFilter.h"
#include <cmath>
#include <cassert>
#include <iostream>

LowpassFilter::LowpassFilter(double cutoffFrequency,
                             double gain,
                             SharedSource & inputSignal)
:RC(1.0/(2.0*M_PI*cutoffFrequency)),
alpha(0),
gain(gain),
sampleRate(0),
lastOutputSampleSet(false),
inputSignal(inputSignal),
alreadyVisited(false),
prepared(false)
{
    assert(cutoffFrequency>0); // perhaps just > 0?
}

std::vector<double> const & LowpassFilter::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(inputSignal != nullptr);
        filter(inputSignal->out(time));
    }
    return buffer;
}
void LowpassFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        inputSignal->ResetVisitedStatus();
    }
}
void LowpassFilter::filter(std::vector<double> const & input){
    
    assert(input.size()>0);
    
    const std::size_t length = buffer.size();
    
    // first sample

    if(lastOutputSampleSet){
        buffer[0] = lastOutputSample + alpha * (gain * input[0]-lastOutputSample);
    }
    else buffer[0] = gain*input[0];
    
    //samples 1 through n-1
    //y[i] := y[i-1] + α * (x[i] - y[i-1])

    for(std::size_t i=1; i<length; i++){
        buffer[i] = buffer[i-1] + alpha * (gain * input[i] - buffer[i-1]);
    }

    // history to be used next buffer
    lastOutputSample = buffer.back();
    lastOutputSampleSet=true;
}
void LowpassFilter::SetSampleRate(double sampleRate){
    const double samplePeriod = 1.0/sampleRate;
    alpha = samplePeriod/(samplePeriod + RC);
    this->sampleRate = sampleRate;
}
void LowpassFilter::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    if(!prepared || frameRate != this->sampleRate || framesPerBuffer != buffer.size()){
        prepared = true;
        alreadyVisited = false;
        
        SetSampleRate(frameRate);
        buffer.resize(framesPerBuffer);
        
        //clear history
        lastOutputSampleSet = false;
        lastOutputSample = 0; //is this necessary?
        
        inputSignal->PrepareToPlay(frameRate, framesPerBuffer);
    }
}
