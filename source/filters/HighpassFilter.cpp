
#include "HighpassFilter.hpp"
#include <cmath>
#include <cassert>

namespace lst
{

HighpassFilter::HighpassFilter(double cutoffFrequency, double gain, Source & inputSignal)
:gain(gain)
,RC(1.0/(2.0*M_PI*cutoffFrequency))
,alpha(0)
,lastInputSample(0)
,lastOutputSample(0)
,inputSignal(inputSignal)
{
    //to avoid divide by zero when calculating RC
    assert(cutoffFrequency > 0);
    // why not throw invalid argument exception
}

void HighpassFilter::Render(long long time)
{
    filter( inputSignal.out() );
}

std::vector<double> HighpassFilter::out() const
{ return buffer; }

std::vector<Source *> HighpassFilter::children()
{
    return {&inputSignal};
}

void HighpassFilter::filter(std::vector<double> const & input)
{
    assert(input.size()>0);

    const std::size_t length = buffer.size();

    // first sample
    buffer[0] =  alpha * (lastOutputSample + gain * (input[0] - lastInputSample));

    // remaining samples
    for(std::size_t i=1; i < length; i++)
    {
        buffer[i] =  alpha * (buffer[i-1] + gain * (input[i] - input[i-1]));
    }

    //store history
    lastInputSample = input.back();
    lastOutputSample = buffer.back();
}

void HighpassFilter::SetSampleRate(double sampleRate)
{
    const double samplePeriod = 1.0/sampleRate;
    alpha = RC/(samplePeriod + RC);
}
void HighpassFilter::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
    
    // clear history
    lastOutputSample = 0;
    lastInputSample = 0;
}

} // namespace lst
