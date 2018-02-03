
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

VQCHQ::VQCHQ(Source & input, Source & baseDelay, Source & depth, Source & frequency, Source & wetDryMix, Source & masterGain, double maxBaseDelay, double maxDepth, /*unused*/ double maxRate, size_t wavetableSize, InterpolationStrategy interpolationStrategy, /*unused*/ bool antiAliasing)
:multiTapDelay(input,interpolationStrategy)
,ft(frequency,time)
,two_pi_f_t(M_2_PI, ft)
,sin_2_pi_f_t(two_pi_f_t)
,cos_2_pi_f_t(two_pi_f_t)
,depth_sin_2_pi_f_t(depth,sin_2_pi_f_t)
,depth_cos_2_pi_f_t(depth,cos_2_pi_f_t)
,delay0(baseDelay, /* + */ depth_sin_2_pi_f_t)
,delay1(baseDelay, /* + */ depth_cos_2_pi_f_t)
,delay2(baseDelay, /* - */ depth_sin_2_pi_f_t)
,delay3(baseDelay, /* - */ depth_cos_2_pi_f_t)
,variableDelayTaps
{
    {multiTapDelay,delay0},
    {multiTapDelay,delay1},
    {multiTapDelay,delay2},
    {multiTapDelay,delay3}
}
,tapGain(0.25,wetDryMix)
,one(1)
,dryGain(one, /* - */ wetDryMix)
,outputMix(masterGain)
{
    // why not make delay time be exactly double the
    // depth so that i never set delay time,
    // instead it is automatically set according to the depth?
    multiTapDelay.ReserveMaximumDelayInSeconds(maxBaseDelay + maxDepth);

    outputMix.AddSource(input, dryGain);

    outputMix.AddSource(variableDelayTaps[0], tapGain);
    outputMix.AddSource(variableDelayTaps[1], tapGain);
    outputMix.AddSource(variableDelayTaps[2], tapGain);
    outputMix.AddSource(variableDelayTaps[3], tapGain);
}
void VQCHQ::Render( long long time )
{
    outputBuffer = outputMix.out();
}
std::vector<double> VQCHQ::out() const
{
    return outputBuffer;
}
void VQCHQ::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VQCHQ::children()
{
    return {&outputMix};
}
    
} // namespace lst
