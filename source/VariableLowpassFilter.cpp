
#include "VariableLowpassFilter.h"
#include <cmath>
#include <cassert>

void VariableLowpassFilter::ResetVisitedStatus(){}

VariableLowpassFilter::VariableLowpassFilter(SharedSource & cutoffFrequency, double gain, SharedSource & inputSignal)
:
gain(gain),
sampleRate(0),
lastOutputSampleSet(false),
inputSignal(inputSignal),
cutoffFrequency(cutoffFrequency),
currentTimeInSamples(-1),
prepared(false)
{
    assert( inputSignal != nullptr );
}

std::vector<double> VariableLowpassFilter::out( long long time )
{
    
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        assert(inputSignal != nullptr);
        assert(cutoffFrequency != nullptr);
        filter(inputSignal->out(time), cutoffFrequency->out(time));
    }
    return buffer;
}

void VariableLowpassFilter::filter(std::vector<double> const & input, std::vector<double> const & cutoff)
{
    assert(input.size() > 0);
    assert(input.size() == cutoff.size());
    
    const std::size_t length = buffer.size();

    //compute first output sample

    {
        //calculate alpha(0):
        assert(cutoff[0] > 0);
        const double RC = 1.0/(2.0 * M_PI * cutoff[0]);
        const double samplePeriod = 1.0/sampleRate;
        const double alpha = samplePeriod/(samplePeriod + RC);
        
        // gain applied to input
        if(lastOutputSampleSet)
        {
            buffer[0] = lastOutputSample + alpha * (gain*input[0]-lastOutputSample);
        }
        // Comment out gain since it is applied later?
        // A unit test would help answer this question:
        else buffer[0] = gain * input[0];
    }
    
    //handle samples 1 through n-1
    //y[i] := y[i-1] + α * (x[i] - y[i-1])

    for(std::size_t i=1; i < length; i++){
        assert(cutoff[i] > 0);
        const double RC = 1.0/(2.0 * M_PI * cutoff[i]);
        const double samplePeriod = 1.0/sampleRate;
        const double alpha = samplePeriod/(samplePeriod + RC);
        buffer[i] = buffer[i-1] + alpha * (gain * input[i] - buffer[i-1]);
    }
    lastOutputSample = buffer.back();
    lastOutputSampleSet = true;
}
void VariableLowpassFilter::SetSampleRate(double sampleRate)
{
    this->sampleRate = sampleRate;
}
void VariableLowpassFilter::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
    
    if(!prepared || frameRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        prepared = true;
        currentTimeInSamples = -1;
        
        SetSampleRate(frameRate);
        buffer.resize(framesPerBuffer);
        
        // clear history
        lastOutputSampleSet = false;
        lastOutputSample = 0;
        
        inputSignal->PrepareToPlay(frameRate, framesPerBuffer);
        cutoffFrequency->PrepareToPlay(frameRate, framesPerBuffer);
    }
}
