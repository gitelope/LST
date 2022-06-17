
#include "LookupOscillator2.hpp"
#include <cassert>

namespace lst
{

LookupOscillator2::LookupOscillator2 (double gain, Source & freq, LookupTable & table)
:gain (gain)
,frameRate (0)
,phase (0)
,frequency (freq)
,table (table)
{}

void LookupOscillator2::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    const auto freq = frequency.out();
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        if (freq[i] >= 0)
        {
            buffer[i] = gain * table.amplitudeViaPhase (phase);
        }
        else
        {
            buffer[i] = gain * table.amplitudeViaPhaseReversePlayback (phase);
        }
        incrementPhaseASample (freq[i]);
    }
}

std::vector<double> LookupOscillator2::out() const
{
    return buffer;
}

std::vector<Source *> LookupOscillator2::children()
{
    return {&frequency};
}

void LookupOscillator2::incrementPhaseASample (double frequency_)
{
    assert (frameRate != 0);
    phase += frequency_ / frameRate;
    if (phase >= 1 || phase < 0) phase-= floor (phase);
    assert (phase >= 0 && phase < 1);
}
void LookupOscillator2::incrementPhase (double increment)
{
    phase += increment;
    if (phase >= 1 || phase < 0) phase-= floor (phase);
    assert (phase>=0 && phase < 1);
}
void LookupOscillator2::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate (sampleRate);
    buffer.assign (framesPerBuffer, 0);
}
void LookupOscillator2::SetSampleRate (double newSampleRate)
{
    frameRate = newSampleRate;
}
void LookupOscillator2::ResetHistory()
{
    phase = 0;
}

} // namespace lst
