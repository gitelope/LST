
#include "Gain.h"
#include <cassert>

void Gain::ResetVisitedStatus(){}

Gain::Gain(double gain)
:
gain(gain),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false)
{}

Gain::Gain(double gain, SharedSource & input)
:
input(input),
gain(gain),
sampleRate(0),
currentTimeInSamples(-1),
prepared(false)
{}

std::vector<double> Gain::out( long long time )
{
    assert(prepared);
    if(time > currentTimeInSamples)
    {
        currentTimeInSamples = time;
        prepared = false;
        auto const & inputSignal = input->out(time);
        assert(buffer.size()>0);
        auto inputIterator = inputSignal.begin();
        for(auto & eachSample : buffer){
            eachSample = gain * *inputIterator++;
        }
    }
    return buffer;
}

void Gain::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        input->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}

void Gain::SetGain(double newGain)
{
    gain = newGain;
}

void Gain::SetInput(SharedSource & newInput)
{
    assert(newInput != nullptr);
    input = newInput;
}