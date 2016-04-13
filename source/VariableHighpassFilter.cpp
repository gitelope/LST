
#include "VariableHighpassFilter.h"
#include <cmath>
#include <cassert>

VariableHighpassFilter::VariableHighpassFilter(SharedSource & cutoffFrequency,
                                               double gain,
                                               SharedSource & inputSignal)
:gain(gain),
sampleRate(0),
inputSignal(inputSignal),
cutoffFrequency(cutoffFrequency),
lastSamplesSet(false),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> const & VariableHighpassFilter::out( unsigned long long int time ){

    if(!alreadyVisited){

        alreadyVisited = true;
        prepared = false;

        assert(inputSignal != nullptr);
        assert(cutoffFrequency != nullptr);
        filter(inputSignal->out(time), cutoffFrequency->out(time));
    }
    return buffer;
}
void VariableHighpassFilter::filter(std::vector<double> const & input, std::vector<double> const & cutoffFrequency){
    
    assert(input.size() > 0);
    assert(input.size() == cutoffFrequency.size());
    
    const std::size_t length = buffer.size();
    
    //first sample

    {
        assert(cutoffFrequency[0] > 0 );
        const double RC = 1.0/(2.0 * M_PI * cutoffFrequency[0]);
        const double samplePeriod = 1.0/sampleRate;
        const double alpha = samplePeriod/(samplePeriod + RC);
        if(lastSamplesSet) buffer[0] =  alpha * (lastOutputSample + gain * input[0] - lastInputSample);
        else buffer[0] = gain * input[0];
    }

    //samples 1 through n-1
    //y[i] := α * (y[i-1] + x[i] - x[i-1])

    for(std::size_t i=1; i < length; i++){
        assert(cutoffFrequency[i] > 0 );
        const double RC = 1.0/(2.0 * M_PI * cutoffFrequency[i]);
        const double samplePeriod = 1.0/sampleRate;
        const double alpha = samplePeriod/(samplePeriod + RC);
        buffer[i] =  alpha * (buffer[i-1] + gain*input[i] - gain*input[i-1]);
    }
    
    //store history
    lastInputSample = gain * input.back();
    lastOutputSample = buffer.back();
    lastSamplesSet=true;
}
void VariableHighpassFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        inputSignal->ResetVisitedStatus();
        cutoffFrequency->ResetVisitedStatus();
    }
}
void VariableHighpassFilter::SetSampleRate(double sampleRate){
    this->sampleRate = sampleRate;
}
void VariableHighpassFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        
        prepared = true;
        alreadyVisited = false;
        
        SetSampleRate(sampleRate);
        buffer.resize(framesPerBuffer);
        
        //clear history
        lastSamplesSet = false;
        lastOutputSample = 0;
        lastInputSample = 0;
        
        inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
        cutoffFrequency->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
