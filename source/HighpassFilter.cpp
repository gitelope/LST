
#include "HighpassFilter.h"
#include <cmath>

HighpassFilter::HighpassFilter(double cutoff_frequency, double sample_rate, std::size_t framesPerBuffer, std::shared_ptr<SoundSource> & inputSignal)
:mInputSignal(inputSignal),
mBuffer(framesPerBuffer)
{
    lastSamplesSet = false;
    cutoffFrequency = cutoff_frequency;
    samplePeriod = 1.0/sample_rate;
    RC = 1.0/(2.0*M_PI*cutoffFrequency);
    alpha = RC/(RC+samplePeriod);
    mVisited=false;
}

std::vector<double> const & HighpassFilter::out(){
    if(!mVisited){
        filter(mInputSignal->out());
        mVisited=true;
    }
    return mBuffer;
}
void HighpassFilter::filter(std::vector<double> const & input){
    
    const std::size_t length = mBuffer.size();
    
    //adjust the next line:
    if(lastSamplesSet) mBuffer.at(0) =  alpha * (lastOutputSample+ input.at(0) - lastInputSample);
    else mBuffer.at(0)=input.at(0);
    
    //y[i] := α * (y[i-1] + x[i] - x[i-1])
    for(std::size_t i=1; i < length; i++){
        mBuffer.at(i) =  alpha * (mBuffer.at(i-1) + input.at(i) - input.at(i-1));
    }
    lastInputSample = input.at(length-1);
    lastOutputSample = mBuffer.at(length-1);
    lastSamplesSet=true;
}
void HighpassFilter::ResetVisitedStatus(){
    if(mVisited){
        mInputSignal->ResetVisitedStatus();
        mVisited=false;
    }
}
