
#include "LookupOscillator.h"
#include <cassert>
#include <iostream>

void LookupOscillator::ResetVisitedStatus(){}

LookupOscillator::LookupOscillator(double gain, double frequency, SharedLookupTable & table)
:
frameRate(0),
frequency_(frequency),
phase(0),
gain_(gain),
table(table),
currentTimeInSamples(-1)
{ assert( table!=nullptr ); }

std::vector<double> LookupOscillator::out(long long time)
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        
        assert(table!=nullptr);
        assert(table->size() != 0);
        assert(buffer.size() != 0);

        for(auto & eachSample : buffer)
        {
            eachSample=gain_*table->amplitudeViaPhase(phase);
            incrementPhaseASample();
        }
    }
    return buffer;
}
void LookupOscillator::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    ResetHistory();
    SetSampleRate(sampleRate);
    buffer.resize(framesPerBuffer);
}
void LookupOscillator::SetFrequency(double frequency)
{
    frequency_ = frequency;
}
double LookupOscillator::frequency()
{
    return frequency_;
}
void LookupOscillator::SetGain(double gain)
{
    gain_ = gain;
}
double LookupOscillator::gain()
{
    return gain_;
}
void LookupOscillator::incrementPhaseASample()
{
    phase += frequency_/frameRate;
    if(phase >= 1) phase--;
}
void LookupOscillator::incrementPhase(double increment)
{
    phase += increment;
    if(phase >= 1) phase--;
}
void LookupOscillator::ResetHistory()
{
    currentTimeInSamples = -1;
    phase = 0;
}
void LookupOscillator::SetSampleRate(double newSampleRate)
{
    assert(newSampleRate != 0);
    frameRate = newSampleRate;
}
