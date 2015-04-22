
#include "HighpassFilter.h"
#include <cmath>

HighpassFilter::HighpassFilter(double cutoff_frequency, double gain,
                               double sample_rate, std::size_t framesPerBuffer,
                               SharedSource & inputSignal)
:cutoffFrequency(cutoff_frequency),
gain(gain),
samplePeriod(1.0/sample_rate),
RC(1.0/(2.0*M_PI*cutoffFrequency)),
alpha(RC/(RC+samplePeriod)),
inputSignal(inputSignal),
buffer(framesPerBuffer)
{}

std::vector<double> const & HighpassFilter::out(){
    if(!alreadyVisited){
        filter(inputSignal->out());
        alreadyVisited=true;
    }
    return buffer;
}
void HighpassFilter::filter(std::vector<double> const & input){
    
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
        inputSignal->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void HighpassFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    //set sample rate
    buffer.resize(framesPerBuffer);
    //reset history
    //reset visited status
}
