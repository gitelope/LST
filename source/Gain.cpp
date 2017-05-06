
#include "Gain.h"
#include <cassert>

Gain::Gain(double gain)
:
gain(gain)
{}

Gain::Gain(double gain, SharedSource & input)
:
input(input),
gain(gain)
{}

void Gain::Render(long long time)
{
    auto const & inputSignal = input->out();
    assert(buffer.size()>0);
    assert(inputSignal.size()>0);
    auto inputIterator = inputSignal.begin();
    for(auto & eachSample : buffer){
        eachSample = gain * *inputIterator++;
    }
}

std::vector<double> Gain::out() const
{
    return buffer;
}

void Gain::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}

std::vector<Source *> Gain::children()
{
    assert(input!=nullptr);
    return {input.get()};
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