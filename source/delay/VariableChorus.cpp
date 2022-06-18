
#include "VariableChorus.hpp"
#include <cassert>
#include <numbers>

namespace lst
{

VariableChorus::VariableChorus (Source & input, Source & dryGain, Source & masterGain, size_t defaultWavetableSize, InterpolationStrategy defaultSineTableInterpolation, InterpolationStrategy inputHistoryInterpolation, bool antiAliasing)
:inputFilter (1/*cutoff*/,1/*input gain*/,input) // set cutoff later
,mixer (masterGain)
,multiTapDelay (antiAliasing ? inputFilter : input, inputHistoryInterpolation)
,sineTable (defaultWavetableSize, defaultSineTableInterpolation)
{
    GenerateWavetable (WaveShape::SINE, sineTable);
    mixer.AddSource (input, dryGain);
}

void VariableChorus::Render (long long /*time*/, size_t /*samplesRequested*/)
{
    outputBuffer = mixer.out();
}
std::vector<double> VariableChorus::out() const
{
    return outputBuffer;
}
void VariableChorus::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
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
    const double maxRelativeFrequency = 1 + 2. * std::numbers::pi * maxDepthTimesRate;
    const double cutoff = Nyquist / maxRelativeFrequency;
    inputFilter.SetCutoff (cutoff);

    ResetHistory();
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VariableChorus::children()
{
    return {&mixer};
}

void VariableChorus::CreateNewTap(Source & gain, Source & baseDelay/*seconds*/, Source & depth/*seconds*/, Source & modulationRate/*Hz*/, double maxBaseDelay, double maxDepth, double maxRate)
{
    // use default sine for waveform
    LookupTable & waveform = sineTable;
    CreateNewTapWithWaveform(gain, baseDelay, depth, modulationRate, waveform, maxBaseDelay, maxDepth, maxRate);
}
void VariableChorus::CreateNewTapWithWaveform(Source &  gain, Source & baseDelay/*seconds*/, Source & depth/*seconds*/, Source & modulationRate/*Hz*/, LookupTable & waveform, double maxBaseDelay, double maxDepth, double maxRate)
{
    chorusTaps.emplace_back(baseDelay,
                            depth,
                            modulationRate,
                            waveform,
                            multiTapDelay);

    mixer.AddSource (chorusTaps.back(), gain);
    
    // used to set cutoff on anti-aliasing filter
    const double maxDepthTimesRate_ = maxDepth * maxRate;
    if(maxDepthTimesRate_ > maxDepthTimesRate) maxDepthTimesRate = maxDepthTimesRate_;
    
    multiTapDelay.ReserveMaximumDelayInSeconds(maxBaseDelay + maxDepth);
}
void VariableChorus::ResetHistory()
{
    multiTapDelay.Reset();
}

/*
std::string VariableChorus::serialized() const
{
    std::string output = "VariableChorus\n";
    std::size_t i = 0;
    for(auto const & eachTap : chorusTaps)
    {
        output.append(std::to_string(i++)+" ");
        output.append(eachTap.serialized());
    }
    return output;
}
*/

}
