
#include "LowpassFilter.hpp"
#include <cassert>
#include <numbers>

namespace lst
{

LowpassFilter::LowpassFilter (double cutoff,
                              double gain,
                              Source & input)
:cutoff (cutoff)
,gain (gain)
,input (input)
{}

void LowpassFilter::SetCutoff (double cutoff_)
{
    cutoff = cutoff_;
    if (sampleRate > 0) SetAlpha (sampleRate);
}

void LowpassFilter::Render (long long /*time*/, size_t samplesRequested)
{
    const auto input_ = input.out();
    assert (input_.size() > 0);

    //  y[i] = (α * g) * x[i] + (1-α) * y[i-1]

    // first sample
    assert (output.size() > 0);
    output[0] = lastOutputSample + alpha * (gain * input_[0] - lastOutputSample);

    // samples 1 through samplesRequested - 1
    for (size_t i = 1; i < samplesRequested; ++i)
    {
        output[i] = output[i-1] + alpha * (gain * input_[i] - output[i-1]);
    }

    // history to be used next buffer
    lastOutputSample = output [samplesRequested - 1];
}

std::vector<double> LowpassFilter::out() const
{ return output; }

std::vector<Source *> LowpassFilter::children()
{
    return children_;
}

void LowpassFilter::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    SetAlpha (sampleRate);
    output.assign (framesPerBuffer, 0);

    // clear history
    lastOutputSample = 0;
}

void LowpassFilter::SetAlpha (double sampleRate)
{
    assert (sampleRate > 0);
    assert (cutoff > 0);
    const double RC = 1. / (2. * std::numbers::pi * cutoff);
    const double samplePeriod = 1.0 / sampleRate;
    alpha = samplePeriod / (samplePeriod + RC);
}

} // namespace lst
