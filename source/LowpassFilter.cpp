
#include "LowpassFilter.h"
#include <cmath>

LowpassFilter::LowpassFilter(double cutoffFrequency,
                             double gain, double sampleRate,
                             std::size_t framesPerBuffer,
                             std::shared_ptr<SoundSource> & inputSignal)
:mBuffer(framesPerBuffer)
{
    lastOutputSampleSet = false;
    
    mCutoffFrequency = cutoffFrequency;
    mSamplePeriod = 1.0/sampleRate;
    mRC = 1.0/(2.0*M_PI*mCutoffFrequency);
    mAlpha = mSamplePeriod/(mSamplePeriod+mRC);
    
    mInputSignal = inputSignal;
    mGain = gain;
}
std::vector<double> const & LowpassFilter::out(){
    if(!mVisited){
        filter(mInputSignal->out());
        mVisited=true;
    }
    return mBuffer;
}
void LowpassFilter::ResetVisitedStatus(){
    if(mVisited){
        mInputSignal->ResetVisitedStatus();
        mVisited=false;
    }
}
void LowpassFilter::filter(std::vector<double> const & input){
    
    const std::size_t length = mBuffer.size();
    
    if(lastOutputSampleSet){
        mBuffer.at(0) = lastOutputSample + mAlpha * (input.at(0)-lastOutputSample);
    }
    //Comment out mGain since it is applied later?
    //A unit test would help answer this question:
    else mBuffer.at(0) = mGain * input.at(0);
    
    //y[i] := y[i-1] + α * (x[i] - y[i-1])
    for(std::size_t i=1; i<length; i++){
        mBuffer.at(i) = mBuffer.at(i-1) + mAlpha * (input.at(i)-mBuffer.at(i-1));
    }
    
    //do not apply gain to y[n-1] (last output sample)
    lastOutputSample
    = mBuffer.at(length-2) + mAlpha * (input.at(length-1)-mBuffer.at(length-2));
    lastOutputSampleSet=true;
    
    //apply gain
    for(auto & eachSample : mBuffer) eachSample *= mGain;
}
