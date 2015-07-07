
#include "LookupOscillator.h"
#include <cassert>
#include <iostream>

LookupOscillator::LookupOscillator
(double gain, double frequency,
 std::shared_ptr<LookupTable> & table)
:frameRate(0),
frequency(frequency),
phase(0),
gain(gain),
table(table),
alreadyVisited(false),
prepared(false)
{ assert(table!=nullptr); }

std::vector<double> const & LookupOscillator::out()
{
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;
        
        assert(table!=nullptr);
        assert(table->size() != 0);
        assert(buffer.size() != 0);

        for(auto & eachSample : buffer)
        {
            eachSample=gain*table->amplitudeViaPhase(phase);
            incrementPhaseASample();
        }
    }
    return buffer;
}
void LookupOscillator::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != frameRate || framesPerBuffer != buffer.size()){
        prepared = true;
        alreadyVisited = false;
        SetSampleRate(sampleRate);
        buffer.resize(framesPerBuffer);
        //mPhase=0;
    }
}
void LookupOscillator::SetFrequency(double frequency)
{
    this->frequency = frequency;
}
void LookupOscillator::SetGain(double gain)
{
    this->gain = gain;
}
void LookupOscillator::ResetVisitedStatus()
{
    alreadyVisited = false;
}
void LookupOscillator::incrementPhaseASample()
{
    phase += frequency/frameRate;
    if(phase >= 1) phase--;
}
void LookupOscillator::incrementPhase(double increment)
{
    phase += increment;
    if(phase >= 1) phase--;
}
void LookupOscillator::ResetHistory()
{
    alreadyVisited=false;
    phase=0;
}
void LookupOscillator::SetSampleRate(double newSampleRate)
{
    if(newSampleRate != frameRate)
    {
        assert(newSampleRate!=0);
        frameRate = newSampleRate;
    }
}