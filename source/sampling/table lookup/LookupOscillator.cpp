
#include "LookupOscillator.hpp"
#include <cassert>

namespace lst
{

LookupOscillator::LookupOscillator (double gain, double frequency, LookupTable & table)
:frameRate(0)
,frequency_(frequency)
,phase(0)
,gain_(gain)
,table(table)
{}

void LookupOscillator::Render (long long /*time*/, size_t samplesRequested)
{
    assert (table.size() != 0);
    assert (samplesRequested <= buffer.size());
    
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        if (frequency_ >= 0)
        {
            buffer[i] = gain_ * table.amplitudeViaPhase (phase);
        }
        else
        {
            buffer[i] = gain_ * table.amplitudeViaPhaseReversePlayback (phase);
        }
        incrementPhaseASample();
    }
}
std::vector<double> LookupOscillator::out() const
{
    return buffer;
}
void LookupOscillator::PrepareToPlay (double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate (sampleRate);
    buffer.assign (framesPerBuffer, 0);
}
double LookupOscillator::frequency() const
{
    return frequency_;
}
double LookupOscillator::gain() const
{
    return gain_;
}
void LookupOscillator::incrementPhaseASample()
{
    assert(frameRate!=0);
    phase += frequency_/frameRate;
    if (phase >= 1 || phase < 0) phase-= floor (phase);
    assert (phase >= 0 && phase < 1);
}
void LookupOscillator::ResetHistory()
{
    phase = 0;
}
void LookupOscillator::SetSampleRate (double newSampleRate)
{
    assert (newSampleRate != 0);
    frameRate = newSampleRate;
}
std::vector<Source *> LookupOscillator::children()
{
    return {};
}

} // namespace lst
