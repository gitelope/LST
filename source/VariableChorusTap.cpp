
#include "VariableChorusTap.h"
#include "VariableLookupOscillator.h"
#include "Source.hpp"
#include <iostream>

using std::cout;
using std::endl;

//pass in max delay time in seconds?
VariableChorusTap::VariableChorusTap(SharedSource & baseDelay, SharedSource & depth, SharedSource & modulationRate, SharedLookupTable & waveform, SharedMultiTapDelay & multitap)
:
multiTapDelay(multitap)
{
    assert(baseDelay != nullptr);
    assert(depth != nullptr);
    assert(modulationRate != nullptr);
    assert(waveform != nullptr);
    assert(multitap != nullptr);
    
    //modulator is most likely a zero-biased waveform at this point.
    modulator
    = std::make_shared<VariableLookupOscillator>(depth,modulationRate,waveform);

    auto modulatorUpcast = SharedSource(modulator);
    
    modulatedTapLengthInSeconds =
    std::make_shared<Add>(baseDelay, modulatorUpcast);
    
    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);
    
    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay, modulatedTapLengthInSecondsUpcast);
}

void VariableChorusTap::Render(long long time)
{
    assert(multiTapDelay!=nullptr);
    assert(variableDelayTap!=nullptr);
    outputBuffer = variableDelayTap->out();
}

std::vector<double> VariableChorusTap::out() const
{
    return outputBuffer;
}

std::vector<Source *> VariableChorusTap::children()
{
    return {modulator.get(),modulatedTapLengthInSeconds.get(),variableDelayTap.get()};
}

void VariableChorusTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
}
void VariableChorusTap::SetMaximumDelayInSeconds(double delayTime)
{
    assert(multiTapDelay!=nullptr);
    multiTapDelay->ReportDelayTapInSeconds(delayTime);
}
std::string VariableChorusTap::serialized()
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
void VariableChorusTap::SetBaseDelay(SharedSource &  baseDelay)
{
    assert( baseDelay != nullptr );
    auto modulatorUpcast = SharedSource(modulator);
    modulatedTapLengthInSeconds->SetInputs(baseDelay, modulatorUpcast);
}
void VariableChorusTap::SetDepth(SharedSource & depth)
{
    assert( depth != nullptr );
    modulator->SetAmpSource(depth);
}
void VariableChorusTap::SetFrequency(SharedSource & frequency)
{
    assert( frequency != nullptr );
    modulator->SetFrequencySource(frequency);
}
void VariableChorusTap::Set(SharedSource & delay, SharedSource & depth, SharedSource & frequency)
{
    assert( delay != nullptr );
    assert( depth != nullptr );
    assert( frequency != nullptr );
    SetBaseDelay(delay);
    SetDepth(depth);
    SetFrequency(frequency);
}
