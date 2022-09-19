
#include "HighpassFilter.hpp"
#include <cassert>
#include <numbers>

namespace lst
{

HighpassFilter::HighpassFilter (double cutoff, double gain, Source & input)
:gain (gain)
,RC (1.0 / (2.0 * std::numbers::pi * cutoff))
,input (input)
{
    assert (cutoff > 0);
}

void HighpassFilter::Render (long long /*time*/, size_t samplesRequested)
{
    const auto input_ = input.out();
    assert (samplesRequested > 0);

    // first sample
    output[0] =  alpha * (lastOutputSample + gain * (input_[0] - lastInputSample));

    // remaining samples
    assert (input_.size() > 0);
    for (std::size_t i = 1; i < samplesRequested; i++)
    {
        output[i] =  alpha * (output[i-1] + gain * (input_[i] - input_[i-1]));
    }

    //store history
    lastInputSample = input_ [samplesRequested - 1];
    lastOutputSample = output [samplesRequested - 1];
}

std::vector<double> HighpassFilter::out() const { return output; }

std::vector<Source *> HighpassFilter::children()
{
    return children_;
}

void HighpassFilter::SetSampleRate (double sampleRate)
{
    assert (sampleRate > 0);
    const double samplePeriod = 1.0 / sampleRate;
    alpha = RC / (samplePeriod + RC);
}
void HighpassFilter::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    SetSampleRate (sampleRate);
    output.resize (framesPerBuffer);
    
    // clear history
    lastOutputSample = 0;
    lastInputSample = 0;
}

} // namespace lst
