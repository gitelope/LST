
#include "LowpassFilter.h"
#include <cmath>
#include <cassert>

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
{}

std::vector<double> const & LowpassFilter::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(inputSignal != nullptr);
        filter(inputSignal->out());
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
    
    if(lastOutputSampleSet){
        buffer.at(0) = lastOutputSample + alpha * (gain*input.at(0)-lastOutputSample);
    }
    //Comment out mGain since it is applied later?
    //A unit test would help answer this question:
    else buffer.at(0) = gain*input.at(0);
    
    //y[i] := y[i-1] + α * (x[i] - y[i-1])
    for(std::size_t i=1; i<length; i++){
        buffer.at(i) = buffer.at(i-1) + alpha * (gain*input.at(i) - buffer.at(i-1));
    }
    
    //do not apply gain to y[n-1] (last output sample)
    lastOutputSample
    = buffer.at(length-2) + alpha * (gain*input.at(length-1) - buffer.at(length-2));
    lastOutputSampleSet=true;
    
    //apply gain
    //for(auto & eachSample : buffer) eachSample *= mGain;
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
