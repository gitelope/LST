
#include "LowpassFilter.hpp"
#include <cmath>
#include <cassert>

namespace lst
{

LowpassFilter::LowpassFilter(double cutoffFrequency,
                             double gain,
                             Source & inputSignal)
:sampleRate(0)
,alpha(0)
,gain(gain)
,lastOutputSample(0)
,inputSignal(inputSignal)
{
    SetCutoff(cutoffFrequency);
}

void LowpassFilter::SetCutoff(double cutoff)
{
    if(cutoff <= 0) throw std::invalid_argument("invalid cutoff value");
    this->cutoff = cutoff;

    // re-compute alpha if it has been already computed in
    // PrepareToPlay (with the last value)
    if(sampleRate!=0) SetAlpha();
}

void LowpassFilter::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    assert(buffer.size() > 0);
    filter(inputSignal.out());
}

std::vector<double> LowpassFilter::out() const
{ return buffer; }

std::vector<Source *> LowpassFilter::children()
{
    return {&inputSignal};
}

void LowpassFilter::filter(std::vector<double> const & input)
{
    
    assert(input.size() > 0);
    assert(buffer.size() > 0);
    
    const std::size_t length = buffer.size();

    //  y[i] = (α * g) * x[i] + (1-α) * y[i-1]

    // first sample
    buffer[0] = lastOutputSample + alpha * (gain * input[0]-lastOutputSample);

    // samples 1 through n-1
    for(std::size_t i=1; i<length; i++)
    {
        buffer[i] = buffer[i-1] + alpha * (gain * input[i] - buffer[i-1]);
    }

    // history to be used next buffer
    lastOutputSample = buffer.back();
}
void LowpassFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(sampleRate <=0) throw std::invalid_argument("invalid sample rate");
    this->sampleRate = sampleRate;
    // sample rate = 0 will result in a divide by zero in SetAlpha
    SetAlpha();

    buffer.resize(framesPerBuffer);

    // clear history
    lastOutputSample = 0;
}

void LowpassFilter::SetAlpha()
{
    // exceptions for invalid arguments:
    // non-positive sample rate and/or cutoff frequency
    // should have been thrown by now
    assert(sampleRate > 0);
    assert(cutoff > 0);
    const double RC = 1./(2.*M_PI*cutoff);
    const double samplePeriod = 1.0/sampleRate;
    alpha = samplePeriod/(samplePeriod + RC);
}

} // namespace lst
