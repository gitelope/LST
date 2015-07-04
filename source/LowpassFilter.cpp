
#include "LowpassFilter.h"
#include <cmath>
#include <cassert>

LowpassFilter::LowpassFilter(double cutoffFrequency,
                             double gain,
                             SharedSource & inputSignal)
:mCutoffFrequency(cutoffFrequency),
mRC(1.0/(2.0*M_PI*mCutoffFrequency)),
mGain(gain),
lastOutputSampleSet(false),
mInputSignal(inputSignal),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> const & LowpassFilter::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(mInputSignal != nullptr);
        filter(mInputSignal->out());
    }
    return buffer;
}
void LowpassFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        mInputSignal->ResetVisitedStatus();
    }
}
void LowpassFilter::filter(std::vector<double> const & input){
    
    assert(input.size()>0);
    
    const std::size_t length = buffer.size();
    
    if(lastOutputSampleSet){
        buffer.at(0) = lastOutputSample + alpha * (mGain*input.at(0)-lastOutputSample);
    }
    //Comment out mGain since it is applied later?
    //A unit test would help answer this question:
    else buffer.at(0) = mGain*input.at(0);
    
    //y[i] := y[i-1] + α * (x[i] - y[i-1])
    for(std::size_t i=1; i<length; i++){
        buffer.at(i) = buffer.at(i-1) + alpha * (mGain*input.at(i) - buffer.at(i-1));
    }
    
    //do not apply gain to y[n-1] (last output sample)
    lastOutputSample
    = buffer.at(length-2) + alpha * (mGain*input.at(length-1) - buffer.at(length-2));
    lastOutputSampleSet=true;
    
    //apply gain
    //for(auto & eachSample : buffer) eachSample *= mGain;
}

void LowpassFilter::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    prepared = true;
    alreadyVisited = false;
    
    //set sample rate
    mSamplePeriod = 1.0/frameRate;
    alpha = mSamplePeriod/(mSamplePeriod+mRC);
    
    
    buffer.resize(framesPerBuffer);
    
    //clear history
    lastOutputSampleSet = false;
    lastOutputSample = 0; //is this necessary?
    
    mInputSignal->PrepareToPlay(frameRate, framesPerBuffer);
}
