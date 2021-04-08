
#include "LookupOscillator2.hpp"
#include <cassert>

namespace lst
{

LookupOscillator2::LookupOscillator2( double gain, Source & freq, LookupTable & table )
:
gain(gain),
frameRate(0),
phase(0),
freqSource(freq),
table(table)
{}

void LookupOscillator2::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    LookupBuffer( freqSource.out() );
}

std::vector<double> LookupOscillator2::out() const
{
    return buffer;
}

std::vector<Source *> LookupOscillator2::children()
{
    return {&freqSource};
}

void LookupOscillator2::LookupBuffer(std::vector<double> const & freq)
{
    for(std::size_t i=0; i<buffer.size(); i++)
    {
        if (freq[i] < 0)
        {
            buffer[i] = gain * table.amplitudeViaPhaseReversePlayback(phase);
        }
        else
        {
            buffer[i] = gain * table.amplitudeViaPhase(phase);
        }
        incrementPhaseASample( freq[i] );
    }
}

void LookupOscillator2::incrementPhaseASample(double frequency)
{
    assert(frameRate!=0);
    phase += frequency/frameRate;
    if(phase >= 1 || phase < 0) phase-= floor(phase);
    assert(phase>=0 && phase < 1);
}
void LookupOscillator2::incrementPhase(double increment)
{
    phase += increment;
    if(phase >= 1 || phase < 0) phase-= floor(phase);
    assert(phase>=0 && phase < 1);
}
void LookupOscillator2::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
}
void LookupOscillator2::SetSampleRate(double newSampleRate)
{
    frameRate = newSampleRate;
}
void LookupOscillator2::ResetHistory()
{
    phase = 0;
}

} // namespace lst
