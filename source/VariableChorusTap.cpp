
#include "VariableChorusTap.h"
#include "VariableLookupOscillator.h"
#include "Source.hpp"
#include <iostream>

using std::cout;
using std::endl;

//pass in max delay time in seconds?
VariableChorusTap::VariableChorusTap(Source * baseDelay, Source * depth, Source * modulationRate, LookupTableNew * waveform, MultiTapDelay * multitap)
:
modulator(depth,modulationRate,waveform),
multiTapDelay(multitap),
modulatedTapLengthInSeconds(baseDelay,&modulator),
variableDelayTap(multiTapDelay,&modulatedTapLengthInSeconds)
{
    assert(baseDelay != nullptr);
    assert(depth != nullptr);
    assert(modulationRate != nullptr);
    assert(waveform != nullptr);
    assert(multitap != nullptr);
}

void VariableChorusTap::Render(long long time)
{
    outputBuffer = variableDelayTap.out();
}

std::vector<double> VariableChorusTap::out() const
{
    return outputBuffer;
}

std::vector<Source *> VariableChorusTap::children()
{
    return {&variableDelayTap};
}

void VariableChorusTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}
void VariableChorusTap::SetMaximumDelayInSeconds(double delayTime)
{
    assert(multiTapDelay!=nullptr);
    multiTapDelay->ReserveMaximumDelayInSeconds(delayTime);
}
std::string VariableChorusTap::serialized() const
{
    // this can't be right, can it?
    using std::to_string;
    std::string output = "VariableChorusTap";
//    output.append(" depth = ");
//    //output.append(to_string(depth()));
//    output.append(" delay = ");
//    //output.append(to_string(delay()));
//    output.append(" freq = ");
//    //output.append(to_string(frequency()));
    output.append("\n");
    return output;
}
void VariableChorusTap::SetBaseDelay(Source * baseDelay)
{
    assert( baseDelay != nullptr );
    modulatedTapLengthInSeconds.SetInputs(baseDelay, &modulator);
}
void VariableChorusTap::SetDepth(Source * depth)
{
    assert( depth != nullptr );
    modulator.SetAmpSource(depth);
}
void VariableChorusTap::SetFrequency(Source * frequency)
{
    assert( frequency != nullptr );
    modulator.SetFrequencySource(frequency);
}
void VariableChorusTap::Set(Source * delay, Source * depth, Source * frequency)
{
    assert( delay != nullptr );
    assert( depth != nullptr );
    assert( frequency != nullptr );
    SetBaseDelay(delay);
    SetDepth(depth);
    SetFrequency(frequency);
}
