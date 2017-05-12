
#include "ChorusTap.h"
#include <iostream>

using std::cout;
using std::endl;

//make use of gain in chorus tap

ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, SharedLookupTable & waveform, SharedMultiTapDelay & multitap)
:
sampleRate(0),
multiTapDelay(multitap)
{
    assert(multitap!=nullptr);
    assert(waveform!=nullptr);
    assert(chorusDepth<=baseDelay);

    modulator
    = std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,waveform);

    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);

    baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay);

    auto baseTapLengthInSecondsUpcast
    = SharedSource(baseTapLengthInSeconds);

    auto modulatorUpcast = SharedSource(modulator);

    modulatedTapLengthInSeconds =
    std::make_shared<Add>(baseTapLengthInSecondsUpcast, modulatorUpcast);

    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);

    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                                          modulatedTapLengthInSecondsUpcast);
}
void ChorusTap::Render(long long time)
{
    // can some of these occur later on?
    // Are most of these redundant because the check occurs later on?
    assert(multiTapDelay!=nullptr);
    assert(modulator!=nullptr);
    assert(baseTapLengthInSeconds!=nullptr);
    assert(modulatedTapLengthInSeconds!=nullptr);
    assert(variableDelayTap!=nullptr);
    
    outputBuffer = variableDelayTap->out();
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
        multiTapDelay->ReportDelayTapInSeconds(baseTapLengthInSeconds->value() * 2.);
    }
    
    outputBuffer.resize(framesPerBuffer);

    multiTapDelay->PrepareToPlay(newSampleRate,framesPerBuffer);
}
std::vector<Source *> ChorusTap::children()
{
    return {modulator.get(),baseTapLengthInSeconds.get(),modulatedTapLengthInSeconds.get(),variableDelayTap.get()};
}
void ChorusTap::SetDelay(double baseDelay)
{
    baseTapLengthInSeconds->SetValue(baseDelay);
}
void ChorusTap::SetDepth(double depth)
{
    modulator->SetGain(depth);
}
void ChorusTap::SetFrequency(double frequency)
{
    modulator->SetFrequency(frequency);
}
void ChorusTap::Set(double delay, double depth, double frequency)
{
    baseTapLengthInSeconds->SetValue(delay);
    modulator->SetGain(depth);
    modulator->SetFrequency(frequency);
}
double ChorusTap::delay()
{
    return baseTapLengthInSeconds->value();
}
double ChorusTap::depth()
{
    return modulator->gain();
}
double ChorusTap::frequency()
{
    return modulator->frequency();
}
std::string ChorusTap::serialized()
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
