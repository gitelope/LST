
#include "ChorusTap.h"
#include <iostream>

using std::cout;
using std::endl;

//make use of gain in chorus tap

ChorusTap::ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, SharedLookupTable & waveform, SharedMultiTapDelay & multitap)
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
    std::make_shared<Add>(baseTapLengthInSecondsUpcast, modulatorUpcast);

    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);

    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                                          modulatedTapLengthInSecondsUpcast);
}
std::vector<double> const & ChorusTap::out( unsigned long long int time ){
    assert(multiTapDelay!=nullptr);
    assert(modulator!=nullptr);
    assert(baseTapLengthInSeconds!=nullptr);
    assert(modulatedTapLengthInSeconds!=nullptr);
    assert(variableDelayTap!=nullptr);
    
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        outputBuffer = variableDelayTap->out(time);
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
double ChorusTap::delay(){
    return baseTapLengthInSeconds->value();
}
double ChorusTap::depth(){
    return modulator->gain();
}
double ChorusTap::frequency(){
    return modulator->frequency();
}
std::string ChorusTap::serialized(){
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
