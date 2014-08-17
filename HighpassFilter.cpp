
#include "HighpassFilter.h"

#ifndef M_PI
#define M_PI  (3.14159265)
#endif

HighpassFilter::HighpassFilter(double cutoff_frequency, double sample_rate, int framesPerBuffer, SoundSource & inputSignal){
    
    mBuffer = std::vector<double>(framesPerBuffer,0);
    lastSamplesSet = false;
    cutoffFrequency = cutoff_frequency;
    samplePeriod = 1.0/sample_rate;
    RC = 1.0/(2.0*M_PI*cutoffFrequency);
    alpha = RC/(RC+samplePeriod);
    mInputSignal=&inputSignal;
    mVisited=false;
}

std::vector<double> const & HighpassFilter::fillBuffer(int length){
    if(!mVisited){
        filter(mInputSignal->fillBuffer(length),length);
        mVisited=true;
    }
    return mBuffer;
}
void HighpassFilter::filter(std::vector<double> input,int length){
    
    //adjust the next line:
    if(lastSamplesSet) mBuffer.at(0) =  alpha * (lastOutputSample+ input.at(0) - lastInputSample);
    else mBuffer.at(0)=input.at(0);
    
    //y[i] := α * (y[i-1] + x[i] - x[i-1])
    for(int i=1; i< length; i++){
        mBuffer.at(i) =  alpha * (mBuffer.at(i-1) + input.at(i) - input.at(i-1));
    }
    lastInputSample = input.at(length-1); lastOutputSample = mBuffer.at(length-1); lastSamplesSet=true;
}
void HighpassFilter::ResetVisitedStatus(){
    if(mVisited){
        mInputSignal->ResetVisitedStatus();
        mVisited=false;
    }
}
