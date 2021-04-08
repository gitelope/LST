
#include "VariableHighpassFilter.hpp"
#include <cmath>
#include <cassert>

namespace lst
{

VariableHighpassFilter::VariableHighpassFilter(Source & cutoffFrequency, double gain, Source & inputSignal)
:gain(gain),
samplePeriod(0),
lastInputSample(0),
lastOutputSample(0),
inputSignal(inputSignal),
cutoffFrequency(cutoffFrequency)
{}

void VariableHighpassFilter::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    filter(inputSignal.out(), cutoffFrequency.out());
}
std::vector<double> VariableHighpassFilter::out() const
{
    return buffer;
}
std::vector<Source *> VariableHighpassFilter::children()
{
    return {&inputSignal,&cutoffFrequency};
}
void VariableHighpassFilter::filter(std::vector<double> const & input, std::vector<double> const & cutoffFrequency)
{
    
    assert(input.size() > 0);
    assert(input.size() == cutoffFrequency.size());
    assert(samplePeriod!=0);
    
    const std::size_t length = buffer.size();
    
    // y[i] = α[i] * (y[i-1] + g * (x[i] - x[i-1]))
    // first sample
    {
        if(cutoffFrequency[0] <= 0) throw std::invalid_argument("invalid cutoff value");
        const double RC = 1.0/(2.0 * M_PI * cutoffFrequency[0]);
        const double alpha = RC/(samplePeriod + RC);
        buffer[0] =  alpha * (lastOutputSample + gain * (input[0] - lastInputSample));
    }
    // remaining samples
    for(std::size_t i=1; i < length; i++)
    {
        if(cutoffFrequency[i] <= 0) throw std::invalid_argument("invalid cutoff value");
        const double RC = 1.0/(2.0 * M_PI * cutoffFrequency[i]);
        const double alpha = RC/(samplePeriod + RC);
        buffer[i] =  alpha * (buffer[i-1] + gain*(input[i] - input[i-1]));
    }

    //store history
    lastInputSample = input.back();
    lastOutputSample = buffer.back();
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

    // clear history
    lastOutputSample = 0;
    lastInputSample = 0;
}

} // namespace lst
