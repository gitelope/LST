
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
{
    //to avoid divide by zero when calculating RC
    assert(cutoffFrequency>0);
}

std::vector<double> const & HighpassFilter::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(inputSignal != nullptr);
        filter( inputSignal->out( time ) );
    }
    return buffer;
}
void HighpassFilter::filter(std::vector<double> const & input){
    
    assert(input.size()>0);

    const std::size_t length = buffer.size();

    //first sample
    if(lastSamplesSet) buffer[0] =  alpha * (lastOutputSample + gain * input[0] - lastInputSample);
    else buffer[0] = gain * input[0];
    
    //samples 1 through n-1
    //y[i] := α * (y[i-1] + x[i] - x[i-1])
    for(std::size_t i=1; i < length; i++){
        buffer[i] =  alpha * (buffer[i-1] + gain*input[i] - gain*input[i-1]);
    }
    
    //store history
    lastInputSample = gain * input.back();
    lastOutputSample = buffer.back();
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
