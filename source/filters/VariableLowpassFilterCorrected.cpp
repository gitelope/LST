
#include "VariableLowpassFilterCorrected.hpp"
#include <cassert>
#include <numbers>

namespace lst
{

VariableLowpassFilterCorrected::VariableLowpassFilterCorrected (Source & cutoff,
                                              double gain,
                                              Source & input)
:gain (gain)
,input (input)
,cutoff (cutoff)
{}

void VariableLowpassFilterCorrected::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested > 0);

    Buffer const & input_ = input.out();
    Buffer const & cutoff_ = cutoff.out();
    assert (input_.size() > 0);
    assert (input_.size() == cutoff_.size());

    assert (samplePeriod > 0);

    // y[i] = (α[i]*g) * x[i] + (1-α[i]) * y[i-1]

    //compute first output sample
    {
        //calculate alpha(0):
        assert (cutoff_[0] > 0);
        const double beta = 1 - cos (2.0 * std::numbers::pi * cutoff_[0] * samplePeriod);
        const double alpha = sqrt(beta * (beta+2.)) - beta;
        //const double RC = 1.0 / (2.0 * std::numbers::pi * cutoff_[0]);
        //const double alpha = samplePeriod / (samplePeriod + RC);

        // gain applied to input
        output[0] = (alpha*gain) * input_[0] + (1-alpha) * lastOutputSample;
    }
    // compute remaining samples
    for (int i = 1; i < samplesRequested; i++)
    {
        assert (cutoff_[i] > 0);
        const double beta = 1 - cos (2.0 * std::numbers::pi * cutoff_[i] * samplePeriod);
        const double alpha = sqrt(beta * (beta+2.)) - beta;
        //const double RC = 1.0 / (2.0 * std::numbers::pi * cutoff_[i]);
        //const double alpha = samplePeriod / (samplePeriod + RC);
        output[i] = output[i-1] + alpha * (gain * input_[i] - output[i-1]);
    }
    lastOutputSample = output [samplesRequested - 1];
}
Buffer const & VariableLowpassFilterCorrected::out() const
{
    return output;
}
void VariableLowpassFilterCorrected::SetSamplePeriod (double sampleRate)
{
    assert (sampleRate > 0);
    samplePeriod = 1. / sampleRate;
}
void VariableLowpassFilterCorrected::PrepareToPlay (double sampleRate, int framesPerBuffer)
{
    SetSamplePeriod (sampleRate);
    output.resize (framesPerBuffer);

    // clear history
    lastOutputSample = 0;
}
std::vector<Source *> VariableLowpassFilterCorrected::children()
{
    return children_;
}

} // namespace lst
