
#include "LowpassFilter.h"
#include <cmath>

LowpassFilter::LowpassFilter(double cutoffFrequency,
                             double gain, double sampleRate,
                             int framesPerBuffer,
                             std::shared_ptr<SoundSource> & inputSignal)
{
    mBuffer = std::vector<double>(framesPerBuffer,0);
    lastOutputSampleSet = false;
    
    mCutoffFrequency = cutoffFrequency;
    mSamplePeriod = 1.0/sampleRate;
    mRC = 1.0/(2.0*M_PI*mCutoffFrequency);
    mAlpha = mSamplePeriod/(mSamplePeriod+mRC);
    
    mInputSignal = inputSignal;
    mGain = gain;
}
std::vector<double> const & LowpassFilter::fillBuffer(size_t length){
    if(!mVisited){
        filter(mInputSignal->fillBuffer(length),length);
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
void LowpassFilter::filter(std::vector<double> const & input, size_t length){
    //can't I just get length from input?
    if(lastOutputSampleSet) mBuffer.at(0) = lastOutputSample + mAlpha * (input.at(0)-lastOutputSample);
    else mBuffer.at(0) = mGain * input.at(0);
    //y[i] := y[i-1] + α * (x[i] - y[i-1])
    for(size_t i=1; i<length; i++) mBuffer.at(i) = mBuffer.at(i-1) + mAlpha * (input.at(i)-mBuffer.at(i-1));
    //do not apply gain to y[n-1] (last output sample)
    lastOutputSample = mBuffer.at(length-2) + mAlpha * (input.at(length-1)-mBuffer.at(length-2)); lastOutputSampleSet=true;
    for(size_t i=0; i<length; i++) mBuffer.at(i) *= mGain;
}
