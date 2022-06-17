
#include "VariableLookupOscillator.hpp"
#include <cassert>

namespace lst
{

VariableLookupOscillator::VariableLookupOscillator (Source & gain, Source & freq, LookupTable & table)
:frameRate (0)
,phase (0)
,gain (gain)
,frequency (freq)
,table (table)
{}

void VariableLookupOscillator::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    const auto freq = frequency.out();
    const auto gain_ = gain.out();

    assert (buffer.size() == gain_.size() && buffer.size() == freq.size());

    for (std::size_t i=0; i < samplesRequested; i++)
    {
        if (freq[i] >= 0)
        {
            buffer[i] = gain_[i] * table.amplitudeViaPhase (phase);
        }
        else
        {
            buffer[i] = gain_[i] * table.amplitudeViaPhaseReversePlayback (phase);
        }
        incrementPhaseASample (freq[i]);
    }
}

std::vector<double> VariableLookupOscillator::out() const
{
    return buffer;
}

void VariableLookupOscillator::incrementPhaseASample (double frequency)
{
    phase += frequency/frameRate;
    if (phase >= 1) phase--;
    else if (phase < 0) phase++;
}
void VariableLookupOscillator::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate (sampleRate);
    buffer.assign (framesPerBuffer, 0);
}
void VariableLookupOscillator::SetSampleRate (double newSampleRate)
{
    frameRate = newSampleRate;
}
void VariableLookupOscillator::ResetHistory()
{
    phase = 0;
}
std::vector<Source *> VariableLookupOscillator::children()
{
    return {&gain, &frequency};
}

} // namespace lst
