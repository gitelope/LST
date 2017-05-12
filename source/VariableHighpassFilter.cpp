
#include "VariableHighpassFilter.h"
#include <cmath>
#include <cassert>

VariableHighpassFilter::VariableHighpassFilter(SharedSource & cutoffFrequency, double gain, SharedSource & inputSignal)
:
gain(gain),
samplePeriod(0),
lastSamplesSet(false),
inputSignal(inputSignal),
cutoffFrequency(cutoffFrequency)
{
    assert(inputSignal != nullptr);
    assert(cutoffFrequency != nullptr);
}

void VariableHighpassFilter::Render(long long time)
{
    assert(inputSignal != nullptr);
    assert(cutoffFrequency != nullptr);
    filter(inputSignal->out(), cutoffFrequency->out());
}
std::vector<double> VariableHighpassFilter::out() const
{
    return buffer;
}
std::vector<Source *> VariableHighpassFilter::children()
{
    return {inputSignal.get(),cutoffFrequency.get()};
}
void VariableHighpassFilter::filter(std::vector<double> const & input, std::vector<double> const & cutoffFrequency)
{
    
    assert(input.size() > 0);
    assert(input.size() == cutoffFrequency.size());
    assert(samplePeriod!=0);
    
    const std::size_t length = buffer.size();
    
    //first sample

    {
        assert(cutoffFrequency[0] > 0 );
        const double RC = 1.0/(2.0 * M_PI * cutoffFrequency[0]);
        const double alpha = samplePeriod/(samplePeriod + RC);
        if( lastSamplesSet )
        {
            buffer[0] =  alpha * (lastOutputSample + gain * input[0] - lastInputSample);
        }
        else buffer[0] = gain * input[0];
    }

    //samples 1 through n-1
    //y[i] := α * (y[i-1] + x[i] - x[i-1])

    for(std::size_t i=1; i < length; i++)
    {
        assert(cutoffFrequency[i] > 0 );
        const double RC = 1.0/(2.0 * M_PI * cutoffFrequency[i]);
        const double alpha = samplePeriod/(samplePeriod + RC);
        buffer[i] =  alpha * (buffer[i-1] + gain*input[i] - gain*input[i-1]);
    }
    
    //store history
    lastInputSample = gain * input.back();
    lastOutputSample = buffer.back();
    lastSamplesSet=true;
}

void VariableHighpassFilter::SetSampleRate(double sampleRate)
{
    assert(sampleRate!=0);
    samplePeriod = 1./sampleRate;
}
void VariableHighpassFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    
    //clear history
    lastSamplesSet = false;
    lastOutputSample = 0;
    lastInputSample = 0;
}
