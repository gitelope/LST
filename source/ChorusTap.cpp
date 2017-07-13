
#include "ChorusTap.h"
#include <iostream>

using std::cout;
using std::endl;

//make use of gain in chorus tap

ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, LookupTableNew * waveform, MultiTapDelay * multitap)
:
sampleRate(0),
multiTapDelay(multitap),
modulator(chorusDepth,modulationFrequency,waveform),
baseTapLengthInSeconds(baseDelay),
modulatedTapLengthInSeconds(&baseTapLengthInSeconds, &modulator),
variableDelayTap(multiTapDelay, &modulatedTapLengthInSeconds)
{
    assert(multitap!=nullptr);
    assert(waveform!=nullptr);
    assert(chorusDepth<=baseDelay);

    multiTapDelay->ReserveMaximumDelayInSeconds(baseDelay+chorusDepth);
}
void ChorusTap::Render(long long time)
{
    outputBuffer = variableDelayTap.out();
}

std::vector<double> ChorusTap::out() const
{
    return outputBuffer;
}
void ChorusTap::PrepareToPlay(double newSampleRate, std::size_t framesPerBuffer)
{
    if(newSampleRate!=sampleRate) // this check necessary?
    {
        sampleRate=newSampleRate;
        multiTapDelay->ReserveMaximumDelayInSeconds(baseTapLengthInSeconds.value() + modulator.gain());
    }
    
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> ChorusTap::children()
{
    return {&variableDelayTap};
}
void ChorusTap::SetDelay(double baseDelay)
{
    baseTapLengthInSeconds.SetValue(baseDelay);
}
void ChorusTap::SetDepth(double depth)
{
    modulator.SetGain(depth);
}
void ChorusTap::SetFrequency(double frequency)
{
    modulator.SetFrequency(frequency);
}
void ChorusTap::Set(double delay, double depth, double frequency)
{
    baseTapLengthInSeconds.SetValue(delay);
    modulator.SetGain(depth);
    modulator.SetFrequency(frequency);
}
double ChorusTap::delay() const
{
    return baseTapLengthInSeconds.value();
}
double ChorusTap::depth() const
{
    return modulator.gain();
}
double ChorusTap::frequency() const
{
    return modulator.frequency();
}
std::string ChorusTap::serialized() const
{
    using std::to_string;
    std::string output = "ChorusTap:";
    output.append(" depth = ");
    output.append(to_string(depth()));
    output.append(" delay = ");
    output.append(to_string(delay()));
    output.append(" freq = ");
    output.append(to_string(frequency()));
    output.append("\n");
    return output;
}
