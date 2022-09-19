
#include "LowpassFilterRef.hpp"
#include <numbers>
#include <cassert>
#include <iostream>

LowpassFilterRef::LowpassFilterRef (double cutoff,
                                    double gain,
                                    SourceRef & inputSignal)
:RC (1.0 / (2.0 * std::numbers::pi * cutoff))
,gain (gain)
,inputSignal (inputSignal)
{
    assert (cutoff > 0);
}

std::vector<double> const & LowpassFilterRef::out (long long time)
{
    if (time > currentTimeInSamples)
    {
        currentTimeInSamples = time;
        prepared = false;
        assert(buffer.size() > 0);
        std::vector<double> const & input = inputSignal.out (time);
        filter(input);
    }
    return buffer;
}

void LowpassFilterRef::filter(std::vector<double> const & input)
{
    
    assert(input.size() > 0);
    assert(buffer.size() > 0);
    
    const std::size_t length = buffer.size();
    
    // first sample

    if(lastOutputSampleSet)
    {
        buffer[0] = lastOutputSample + alpha * (gain * input[0]-lastOutputSample);
    }
    else buffer[0] = gain*input[0];
    
    //samples 1 through n-1
    //y[i] := y[i-1] + α * (x[i] - y[i-1])

    for(std::size_t i=1; i<length; i++)
    {
        buffer[i] = buffer[i-1] + alpha * (gain * input[i] - buffer[i-1]);
    }

    // history to be used next buffer
    lastOutputSample = buffer.back();
    lastOutputSampleSet=true;
}
void LowpassFilterRef::SetSampleRate (double sampleRate_)
{
    assert (sampleRate_ > 0);
    sampleRate = sampleRate_;
    const double samplePeriod = 1.0 / sampleRate;
    alpha = samplePeriod / (samplePeriod + RC);
}
void LowpassFilterRef::PrepareToPlay (double sampleRate_, std::size_t framesPerBuffer)
{
    if (!prepared || sampleRate_ != sampleRate || framesPerBuffer != buffer.size())
    {
        prepared = true;
        currentTimeInSamples = -1;
        
        SetSampleRate (sampleRate_);
        buffer.resize (framesPerBuffer);
        
        //clear history
        lastOutputSampleSet = false;
        lastOutputSample = 0; //is this necessary?
        
        inputSignal.PrepareToPlay (sampleRate, framesPerBuffer);
    }
}
