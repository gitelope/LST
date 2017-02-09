
#include "VariableLookupOscillator.h"
#include <iostream>
#include <cassert>

VariableLookupOscillator::VariableLookupOscillator( SharedSource & gain, SharedSource & freq, SharedLookupTable & table)
:
frameRate(0),
phase(0),
gain(gain),
frequency(freq),
table(table),
currentTimeInSamples(-1),
prepared(false)
{
    assert(freq!=nullptr);
    assert(table!=nullptr);
}

std::vector<double> VariableLookupOscillator::out( long long time )
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        LookupBuffer(gain->out(time),frequency->out(time));
    }
    return buffer;
}

void VariableLookupOscillator::LookupBuffer(std::vector<double> const & gain, std::vector<double> const & freq)
{
    assert(buffer.size() == gain.size() && buffer.size() == freq.size());
    for(std::size_t i=0; i<buffer.size(); i++)
    {
        buffer[i]=gain[i]*table->amplitudeViaPhase(phase);
        //could this class do something useful with negative frequencies?
        //assert(freq[i] >=0);
        incrementPhaseASample(freq[i]);
    }
    //would it be better to increment phase all at once?
}

void VariableLookupOscillator::incrementPhaseASample(double frequency)
{
    phase += frequency/frameRate;
    if (phase >= 1) phase--;
    else if (phase < 0) phase++;
}
void VariableLookupOscillator::incrementPhase(double increment)
{
    phase += increment;
    if (phase >= 1) phase--;
    else if (phase < 0) phase++;
}
void VariableLookupOscillator::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != frameRate || framesPerBuffer != buffer.size())
    {
        prepared = true;
        ResetHistory();
        SetSampleRate(sampleRate);
        buffer.resize(framesPerBuffer);
        frequency->PrepareToPlay(sampleRate, framesPerBuffer);
        gain->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void VariableLookupOscillator::SetSampleRate(double newSampleRate)
{
    frameRate = newSampleRate;
}
void VariableLookupOscillator::ResetHistory()
{
    currentTimeInSamples = -1;
    phase = 0;
}
void VariableLookupOscillator::SetAmpSource(SharedSource & gain)
{
    assert(gain != nullptr);
    this->gain = gain;
}
void VariableLookupOscillator::SetFrequencySource(SharedSource & frequency)
{
    assert(frequency != nullptr);
    this->frequency = frequency;
}