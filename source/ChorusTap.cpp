
#include "ChorusTap.h"
#include <iostream>

using std::cout;
using std::endl;

//make use of gain in chorus tap

ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, std::shared_ptr<LookupTable> & waveform, std::shared_ptr<MultiTapDelay> & multitap)
:sampleRate(0),
multiTapDelay(multitap),
alreadyVisited(false),
prepared(false)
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
    std::make_shared<Sum>(baseTapLengthInSecondsUpcast, modulatorUpcast);

    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);

    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                                          modulatedTapLengthInSecondsUpcast);
}
std::vector<double> const & ChorusTap::out(){
    assert(multiTapDelay!=nullptr);
    assert(modulator!=nullptr);
    assert(baseTapLengthInSeconds!=nullptr);
    assert(modulatedTapLengthInSeconds!=nullptr);
    assert(variableDelayTap!=nullptr);
    
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        outputBuffer = variableDelayTap->out();
    }
    return outputBuffer;
}
void ChorusTap::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        variableDelayTap->ResetVisitedStatus();
    }
}
void ChorusTap::PrepareToPlay(double newSampleRate, std::size_t framesPerBuffer){

    if(!prepared || newSampleRate != this->sampleRate || framesPerBuffer != outputBuffer.size()){
        alreadyVisited = false;
        prepared = true;
    
        if(newSampleRate!=sampleRate){
            sampleRate=newSampleRate;
            multiTapDelay->ReportDelayTapInSeconds(baseTapLengthInSeconds->value() * 2.);
        }
    
        outputBuffer.resize(framesPerBuffer);

        //Chorus handles this:
        //multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
    
        modulator->PrepareToPlay(sampleRate,framesPerBuffer);
    
        baseTapLengthInSeconds->PrepareToPlay(sampleRate,framesPerBuffer);
        modulatedTapLengthInSeconds->PrepareToPlay(sampleRate, framesPerBuffer);
        variableDelayTap->PrepareToPlay(sampleRate, framesPerBuffer);
    }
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
