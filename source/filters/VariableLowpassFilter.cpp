
#include "VariableLowpassFilter.hpp"
#include <cmath>
#include <cassert>

namespace lst
{

VariableLowpassFilter::VariableLowpassFilter(Source & cutoffFrequency, double gain, Source & inputSignal)
:gain(gain)
,samplePeriod(0)
,lastOutputSample(0)
,inputSignal(inputSignal)
,cutoffFrequency(cutoffFrequency)
{}

void VariableLowpassFilter::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    filter(inputSignal.out(), cutoffFrequency.out());
}
std::vector<double> VariableLowpassFilter::out() const
{
    return buffer;
}

void VariableLowpassFilter::filter(std::vector<double> const & input, std::vector<double> const & cutoff)
{
    assert(input.size() > 0);
    assert(input.size() == cutoff.size());
    assert(samplePeriod != 0);

    const std::size_t length = buffer.size();

    // y[i] = (α[i]*g) * x[i] + (1-α[i]) * y[i-1]

    //compute first output sample
    {
        //calculate alpha(0):
        if(cutoff[0] <= 0) throw std::invalid_argument("invalid cutoff value");
        const double RC = 1.0/(2.0 * M_PI * cutoff[0]);
        const double alpha = samplePeriod/(samplePeriod + RC);
        
        // gain applied to input
        buffer[0] = (alpha*gain)*input[0] + (1-alpha)*lastOutputSample;
    }

    for(std::size_t i=1; i < length; i++)
    {
        if(cutoff[i] <= 0) throw std::invalid_argument("invalid cutoff value");
        const double RC = 1.0/(2.0 * M_PI * cutoff[i]);
        const double alpha = samplePeriod/(samplePeriod + RC);
        buffer[i] = buffer[i-1] + alpha * (gain * input[i] - buffer[i-1]);
    }
    lastOutputSample = buffer.back();
}
void VariableLowpassFilter::SetSampleRate(double sampleRate)
{
    if(sampleRate<=0) throw std::invalid_argument("sample rate must be positive");
    samplePeriod = 1./sampleRate;
}
void VariableLowpassFilter::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
    SetSampleRate(frameRate);
    buffer.resize(framesPerBuffer);
    
    // clear history
    lastOutputSample = 0;
}
std::vector<Source *> VariableLowpassFilter::children()
{
    return {&inputSignal,&cutoffFrequency};
}

} // namespace lst
