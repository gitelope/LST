
#include "ChorusTap.h"
#include <iostream>

//make use of gain in chorus tap

ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, std::shared_ptr<LookupTable> & waveform, double sampleRate, std::size_t framesPerBuffer, std::shared_ptr<MultiTapDelay> & multitap)
:sampleRate(sampleRate),
multiTapDelay(multitap)
{
    std::cout << "ChorusTap::ChorusTap called" << std::endl;
    assert(multitap!=nullptr);
    assert(waveform!=nullptr);
    assert(chorusDepth<=baseDelay);

    modulator=std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sampleRate,framesPerBuffer,waveform);
    
    multiTapDelay->ReportDelayTapInSamples(baseDelay * 2. * sampleRate);
    
    baseTapLengthInSeconds =
    std::make_shared<Constant>(baseDelay,framesPerBuffer);
    
    auto baseTapLengthInSecondsUpcast
    = SharedSource(baseTapLengthInSeconds);
    
    auto modulatorUpcast = SharedSource(modulator);
    
    modulatedTapLengthInSeconds =
    std::make_shared<Sum>(baseTapLengthInSecondsUpcast, modulatorUpcast, framesPerBuffer);
    
    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);
    
    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                                          modulatedTapLengthInSecondsUpcast,
                                                          framesPerBuffer, sampleRate);
}
std::vector<double> const & ChorusTap::out(){
    assert(multiTapDelay!=nullptr);
    assert(modulator!=nullptr);
    assert(baseTapLengthInSeconds!=nullptr);
    assert(modulatedTapLengthInSeconds!=nullptr);
    assert(variableDelayTap!=nullptr);
    
    if(!alreadyVisited){
        outputBuffer = variableDelayTap->out();
        alreadyVisited = true;
    }
    return outputBuffer;
}
void ChorusTap::ResetVisitedStatus(){
    if(alreadyVisited){
        variableDelayTap->ResetVisitedStatus();
        alreadyVisited = false;
    }
}
void ChorusTap::PrepareToPlay(double newSampleRate, std::size_t framesPerBuffer){

    if(newSampleRate!=sampleRate){
        sampleRate=newSampleRate;
        multiTapDelay->ReportDelayTapInSamples(baseTapLengthInSeconds->value() * 2. * sampleRate);
    }
    
    outputBuffer.resize(framesPerBuffer);
    
    alreadyVisited=false;
    
    //Chorus handles this:
    //multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
    
    modulator->PrepareToPlay(sampleRate,framesPerBuffer);
    baseTapLengthInSeconds->PrepareToPlay(sampleRate,framesPerBuffer);
    modulatedTapLengthInSeconds->PrepareToPlay(sampleRate, framesPerBuffer);
    variableDelayTap->PrepareToPlay(sampleRate, framesPerBuffer);
}
void ChorusTap::SetDelay(double baseDelay){
    baseTapLengthInSeconds->SetValue(baseDelay);
}
void ChorusTap::SetDepth(double depth){
    modulator->SetGain(depth);
}
void ChorusTap::SetFrequency(double frequency){
    modulator->SetFrequency(frequency);
}
void ChorusTap::Set(double delay, double depth, double frequency){
    baseTapLengthInSeconds->SetValue(delay);
    modulator->SetGain(depth);
    modulator->SetFrequency(frequency);
}
//const double baseDelay = 0.05; //seconds
//const double chorusDepth = 0.0002; //seconds
//const double modulationFrequency = 4.9; //Hz