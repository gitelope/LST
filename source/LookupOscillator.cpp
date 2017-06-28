
#include "LookupOscillator.h"
#include <cassert>
#include <iostream>

LookupOscillator::LookupOscillator(double gain, double frequency, LookupTable * table)
:
frameRate(0),
frequency_(frequency),
phase(0),
gain_(gain),
table(table)
{ assert( table!=nullptr ); }

void LookupOscillator::Render(long long time)
{
    assert(table!=nullptr);
    assert(table->size() != 0);
    assert(buffer.size() != 0);
    
    for(auto & eachSample : buffer)
    {
        if (frequency_ < 0)
        {
            eachSample = gain_ * table->amplitudeViaPhaseReversePlayback(phase);
        }
        else
        {
            eachSample = gain_ * table->amplitudeViaPhase(phase);
        }

        incrementPhaseASample();
    }
}
std::vector<double> LookupOscillator::out() const
{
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
double LookupOscillator::frequency() const
{
    return frequency_;
}
void LookupOscillator::SetGain(double gain)
{
    gain_ = gain;
}
double LookupOscillator::gain() const
{
    return gain_;
}
void LookupOscillator::incrementPhaseASample()
{
    assert(frameRate!=0);
    phase += frequency_/frameRate;
    if(phase >= 1 || phase < 0) phase-= floor(phase);
    assert(phase>=0 && phase < 1);
}
void LookupOscillator::incrementPhase(double increment)
{
    phase += increment;
    if(phase >= 1 || phase < 0) phase-= floor(phase);
    assert(phase>=0 && phase < 1);
}
void LookupOscillator::ResetHistory()
{
    phase = 0;
}
void LookupOscillator::SetSampleRate(double newSampleRate)
{
    assert(newSampleRate != 0);
    frameRate = newSampleRate;
}
std::vector<Source *> LookupOscillator::children()
{
    return {};
}