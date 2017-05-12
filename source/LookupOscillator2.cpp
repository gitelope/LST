
#include "LookupOscillator2.h"
#include <cassert>

LookupOscillator2::LookupOscillator2( double gain, SharedSource & freq, SharedLookupTable & table )
:
gain(gain),
frameRate(0),
phase(0),
freqSource(freq),
table(table)
{
    assert(freq!=nullptr);
    assert(table!=nullptr);
}

void LookupOscillator2::Render(long long time)
{
    LookupBuffer( freqSource->out() );
}

std::vector<double> LookupOscillator2::out() const
{
    return buffer;
}

std::vector<Source *> LookupOscillator2::children()
{
    return {freqSource.get()};
}

void LookupOscillator2::LookupBuffer(std::vector<double> const & freq)
{
    for(std::size_t i=0; i<buffer.size(); i++)
    {
        buffer.at(i) = gain * table->amplitudeViaPhase(phase);
        incrementPhaseASample( freq.at(i) );
    }
    //would it be better to increment phase all at once?
}

void LookupOscillator2::incrementPhaseASample(double frequency)
{
    assert(frameRate!=0);
    phase += frequency/frameRate;
    if(phase >= 1) phase--;
}
void LookupOscillator2::incrementPhase(double increment)
{
    phase += increment;
    if(phase >= 1) phase--;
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