
#include "LowpassFilter.h"
#include <cmath>

LowpassFilter::LowpassFilter(double cutoffFrequency,
                             double gain, double sampleRate,
                             std::size_t framesPerBuffer,
                             SharedSource & inputSignal)
:mCutoffFrequency(cutoffFrequency),
mSamplePeriod(1.0/sampleRate),
mRC(1.0/(2.0*M_PI*mCutoffFrequency)),
mAlpha(mSamplePeriod/(mSamplePeriod+mRC)),
mGain(gain),
lastOutputSampleSet(false),
mInputSignal(inputSignal),
buffer(framesPerBuffer)
{}

std::vector<double> const & LowpassFilter::out(){
    if(!alreadyVisited){
        filter(mInputSignal->out());
        alreadyVisited=true;
    }
    return buffer;
}
void LowpassFilter::ResetVisitedStatus(){
    if(alreadyVisited){
        mInputSignal->ResetVisitedStatus();
        alreadyVisited=false;
    }
}
void LowpassFilter::filter(std::vector<double> const & input){
    
    const std::size_t length = buffer.size();
    
    if(lastOutputSampleSet){
        buffer.at(0) = lastOutputSample + mAlpha * (mGain*input.at(0)-lastOutputSample);
    }
    //Comment out mGain since it is applied later?
    //A unit test would help answer this question:
    else buffer.at(0) = mGain*input.at(0);
    
    //y[i] := y[i-1] + α * (x[i] - y[i-1])
    for(std::size_t i=1; i<length; i++){
        buffer.at(i) = buffer.at(i-1) + mAlpha * (mGain*input.at(i) - buffer.at(i-1));
    }
    
    //do not apply gain to y[n-1] (last output sample)
    lastOutputSample
    = buffer.at(length-2) + mAlpha * (mGain*input.at(length-1) - buffer.at(length-2));
    lastOutputSampleSet=true;
    
    //apply gain
    //for(auto & eachSample : buffer) eachSample *= mGain;
}

void LowpassFilter::PrepareToPlay(double frameRate, std::size_t framesPerBuffer){
    //set sample rate
    buffer.resize(framesPerBuffer);
    //clear history
    //reset visited status
}
