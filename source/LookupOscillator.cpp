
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
        // if frequency is negative (reverse playback),
        // then play the sample that *ends* at this time,
        // i.e. play the previous sample:
        double adjustedPhase = phase;
        if (frequency_ < 0)
        {
            // set adjustedPhase to beginning of
            // sample which ends at phase:
            // (adding a neg. value)
            adjustedPhase += frequency_/frameRate;

            if(adjustedPhase<0) adjustedPhase++;
            assert(adjustedPhase>=0 && adjustedPhase<1);
        }

        eachSample = gain_ * table->amplitudeViaPhase(adjustedPhase);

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
    phase += frequency_/frameRate;
    if(phase >= 1) phase--;
    if(phase < 0) phase++;
    assert(phase>=0 && phase < 1);
}
void LookupOscillator::incrementPhase(double increment)
{
    phase += increment;
    if(phase >= 1) phase--;
    if(phase < 0) phase++;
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