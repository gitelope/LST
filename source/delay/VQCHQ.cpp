
#include "VQCHQ.hpp"
#include <cassert>

namespace lst
{

void TimeInSeconds::Render(long long timeInSamples)
{
    for(size_t n = 0; n < outputBuffer.size(); ++n)
    {
        outputBuffer[n] = (n + timeInSamples) * samplePeriod;
    }
}

std::vector<double> TimeInSeconds::out() const
{
    return outputBuffer;
}

void TimeInSeconds::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    samplePeriod = 1./sampleRate;
    outputBuffer.resize(framesPerBuffer);
    
}

std::vector<Source *> TimeInSeconds::children()
{
    return {};
}

// maxRate not used

// anti-aliasing filter between input and mtd

VQCHQ::VQCHQ (Source & input,
              Source & depth,
              Source & frequency,
              Source & wetDryMix,
              Source & masterGain,

              double maxDepth,
              double maxRate,
              InterpolationStrategy inputInterpolation,
              bool antiAliasing)

:inputFilter (1/*cutoff*/,1/*input gain*/,input) // set cutoff later
,maxDepthTimesRate (maxDepth*maxRate)
,multiTapDelay (antiAliasing ? inputFilter : input, inputInterpolation)
,ft (frequency,time)
,omega_t (2.*M_PI, ft)
,sin_omega_t (omega_t)
,cos_omega_t (omega_t)
,depth_sin_omega_t (depth,sin_omega_t)
,depth_cos_omega_t (depth,cos_omega_t)
,delay0 (depth, /* + */ depth_sin_omega_t)
,delay1 (depth, /* + */ depth_cos_omega_t)
,delay2 (depth, /* - */ depth_sin_omega_t)
,delay3 (depth, /* - */ depth_cos_omega_t)
,variableDelayTaps
{
    {multiTapDelay,delay0},
    {multiTapDelay,delay1},
    {multiTapDelay,delay2},
    {multiTapDelay,delay3}
}
// Note: tap gain = 1/2, not 1/4 = 1/taps
// factor of 2 was added to make (wet) tap
// mix as loud as original signal.
// somewhat arbitrary choice
// maybe try sqrt(2) instead.
// optimal value could be determined by amount of cross-correlation
,tapGain (0.5,wetDryMix)

,one (1)
,dryGain (one, /* - */ wetDryMix)
,outputMix (masterGain)
{
    // why not make delay time be exactly double the
    // depth so that i never set delay time,
    // instead it is automatically set according to the depth?
    multiTapDelay.ReserveMaximumDelayInSeconds (2 * maxDepth);

    outputMix.AddSource (input, dryGain);

    outputMix.AddSource (variableDelayTaps[0], tapGain);
    outputMix.AddSource (variableDelayTaps[1], tapGain);
    outputMix.AddSource (variableDelayTaps[2], tapGain);
    outputMix.AddSource (variableDelayTaps[3], tapGain);
}
void VQCHQ::Render (long long /*time*/)
{
    outputBuffer = outputMix.out();
}
std::vector<double> VQCHQ::out() const
{
    return outputBuffer;
}
void VQCHQ::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    // calculate cutoff frequency for anti-aliasing filter

    // Let
    // D(t) be the tap delay in seconds,
    // d the chorus depth in seconds,
    // f the modulation rate, and
    // R(t) be the relative frequency of the sound coming from the tap

    // D(t) = d sin(2*pi*f*t) + b
    // D'(t) = 2*pi*f*d cos(2*pi*f*t)
    // R(t) = D'(t) + 1
    // = 1 + 2pifd cos(2pift)
    // max(R(t)) = max(1 + 2pifd cos(2pift))
    // = 1 + 2pi*f*d

    // calculate 1 + 2pi*f*d for each tap where
    // f is the maximum modulation rate and d the maximum depth
    // let the largest calculated R(t)_max be used to calculate filter cutoff:

    // fc = Nyquist / R(t)_max

    const double Nyquist = sampleRate/2.;
    const double maxRelativeFrequency = 1 + 2.*M_PI*maxDepthTimesRate;
    const double cutoff = Nyquist / maxRelativeFrequency;
    inputFilter.SetCutoff(cutoff);

    multiTapDelay.Reset();
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VQCHQ::children()
{
    return {&outputMix};
}
    
} // namespace lst
