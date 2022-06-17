
#include "VariableHighpassFilter.hpp"
#include <cassert>
#include <numbers>

namespace lst
{

VariableHighpassFilter::VariableHighpassFilter (Source & cutoff, double gain, Source & input)
:gain (gain)
,input (input)
,cutoff (cutoff)
{}

void VariableHighpassFilter::Render (long long /*time*/, size_t samplesRequested)
{
    const auto input_ = input.out();
    const auto cutoff_ = cutoff.out();

    assert (input_.size() > 0);
    assert (input_.size() == cutoff_.size());
    assert (samplePeriod != 0);

    // y[i] = α[i] * (y[i-1] + g * (x[i] - x[i-1]))
    // first sample
    {
        assert (samplesRequested > 0);
        assert (cutoff_[0] > 0);
        const double RC = 1.0 / (2.0 * std::numbers::pi * cutoff_[0]);
        const double alpha = RC / (samplePeriod + RC);
        output[0] =  alpha * (lastOutputSample + gain * (input_[0] - lastInputSample));
    }
    // remaining samples
    for (size_t i = 1; i < samplesRequested; i++)
    {
        assert (cutoff_[i] > 0);
        const double RC = 1.0 / (2.0 * std::numbers::pi * cutoff_[i]);
        const double alpha = RC / (samplePeriod + RC);
        output[i] =  alpha * (output[i-1] + gain * (input_[i] - input_[i-1]));
    }

    //store history
    lastInputSample = input_ [samplesRequested-1];
    lastOutputSample = output [samplesRequested-1];
}
std::vector<double> VariableHighpassFilter::out() const
{
    return output;
}
std::vector<Source *> VariableHighpassFilter::children()
{
    return children_;
}

void VariableHighpassFilter::SetSamplePeriod (double sampleRate)
{
    assert (sampleRate!=0);
    samplePeriod = 1./sampleRate;
}
void VariableHighpassFilter::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    SetSamplePeriod (sampleRate);
    output.resize (framesPerBuffer);

    // clear history
    lastOutputSample = 0;
    lastInputSample = 0;
}

} // namespace lst
