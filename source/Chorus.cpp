
#include "Chorus.h"
#include "Source.h"
#include <cassert>
#include "Constant.h"
#include "LookupOscillator.h"
#include "Adder.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include <memory>

//make use of gain in chorus tap


ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, std::shared_ptr<LookupTable> & waveform, double sampleRate, std::size_t framesPerBuffer, std::shared_ptr<MultiTapDelay> & multitap)
:multiTapDelay(multitap)
{
    assert(chorusDepth<=baseDelay);
    
    modulator=std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sampleRate,framesPerBuffer,waveform);
    
    multiTapDelay->ReportDelayTapInSamples(baseDelay * 2. * sampleRate);
    
    baseTapLengthInSeconds =
    std::make_shared<Constant>(baseDelay,framesPerBuffer);
    
    auto baseTapLengthInSecondsUpcast
    = SharedSource(baseTapLengthInSeconds);
    
    auto modulatorUpcast
    = SharedSource(modulator);
    
    modulatedTapLengthInSeconds =
    std::make_shared<Adder>(baseTapLengthInSecondsUpcast, modulatorUpcast, framesPerBuffer);
    
    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);
    
    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                        modulatedTapLengthInSecondsUpcast,
                                        framesPerBuffer, sampleRate);
}

//const double baseDelay = 0.05; //seconds
//const double chorusDepth = 0.0002; //seconds
//const double modulationFrequency = 4.9; //Hz

Chorus::Chorus(double sampleRate, std::size_t framesPerBuffer)
:sampleRate(sampleRate),
framesPerBuffer(framesPerBuffer),
outputBuffer(this->framesPerBuffer)
{}

std::vector<double> const & Chorus::out(){
    return mixer->out();
}
void Chorus::RegisterInput(std::shared_ptr<Source> & input){
    multiTapDelay->RegisterSource(input);
}
void Chorus::CreateNewTap(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    assert(chorusDepth<=baseDelay);

    multiTapDelay->ReportDelayTapInSamples(baseDelay * 2. *sampleRate);
    
    SharedSource tapModulator =
    std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sampleRate,framesPerBuffer,sineTable);
    
    SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay,framesPerBuffer);
    
    SharedSource tapTimeInSeconds =
    std::make_shared<Adder>(baseTapLengthInSeconds,tapModulator,framesPerBuffer);
    
    SharedSource delayTap =
    std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds,
                                       framesPerBuffer, sampleRate);
    mixer->AddSource(delayTap,gain);
}
void Chorus::CreateNewTapWithWaveform(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/, std::shared_ptr<LookupTable> & waveform)
{
    assert(chorusDepth<=baseDelay);
    
    multiTapDelay->ReportDelayTapInSamples(baseDelay * 2. *sampleRate);
    assert(chorusDepth<=baseDelay);
    
    SharedSource tapModulator =
    std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sampleRate,framesPerBuffer,waveform);
    
    SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay,framesPerBuffer);
    
    SharedSource tapTimeInSeconds =
    std::make_shared<Adder>(baseTapLengthInSeconds,tapModulator,framesPerBuffer);
    
    SharedSource delayTap =
    std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds,
                                       framesPerBuffer, sampleRate);
    mixer->AddSource(delayTap,gain);
}