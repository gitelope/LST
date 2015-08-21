
#include "ChorusTapV.h"
#include <iostream>

using std::cout;
using std::endl;

//make use of gain in chorus tap

ChorusTapV::ChorusTapV(SharedSource & baseDelay, SharedSource & depth, SharedSource & modulationRate, SharedLookupTable & waveform, SharedMultiTapDelay & multitap)
:baseTapLengthInSeconds(baseDelay),
sampleRate(0),
multiTapDelay(multitap),
alreadyVisited(false),
prepared(false)
{
    assert(multitap!=nullptr);
    assert(waveform!=nullptr);
    
    //assert(chorusDepth<=baseDelay);
    
    modulator
    = std::make_shared<LookupOscillatorV>(depth,modulationRate,waveform);
    
    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);

    
    auto baseTapLengthInSecondsUpcast
    = SharedSource(baseTapLengthInSeconds);
    
    auto modulatorUpcast = SharedSource(modulator);
    
    modulatedTapLengthInSeconds =
    std::make_shared<Add>(baseTapLengthInSecondsUpcast, modulatorUpcast);
    
    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);
    
    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                                          modulatedTapLengthInSecondsUpcast);
}
std::vector<double> const & ChorusTapV::out(){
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
void ChorusTapV::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        variableDelayTap->ResetVisitedStatus();
    }
}
void ChorusTapV::PrepareToPlay(double newSampleRate, std::size_t framesPerBuffer){
    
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
void ChorusTapV::SetDelay(SharedSource & baseDelay){
    assert(baseDelay != nullptr);
    baseTapLengthInSeconds = baseDelay;
}
void ChorusTapV::SetDepth(SharedSource & depth){
    assert(depth != nullptr);
    modulator->SetGainSource(depth);
}
void ChorusTapV::SetFrequency(SharedSource & frequency){
    assert(frequency != nullptr);
    modulator->SetFrequencySource(frequency);
}
void ChorusTapV::Set(SharedSource & delay, SharedSource & depth, SharedSource & frequency){
    assert(delay != nullptr);
    assert(depth != nullptr);
    assert(frequency != nullptr);
    baseTapLengthInSeconds = delay;
    modulator->SetGainSource(depth);
    modulator->SetFrequencySource(frequency);
}
//double ChorusTapV::delay(){
//    return baseTapLengthInSeconds->value();
//}
//double ChorusTapV::depth(){
//    return modulator->gain();
//}
//double ChorusTapV::frequency(){
//    return modulator->frequency();
//}
std::string ChorusTapV::serialized(){
    using std::to_string;
    std::string output = "ChorusTapV:";
    output.append(" depth = ");
    //output.append(to_string(depth()));
    output.append(" delay = ");
    //output.append(to_string(delay()));
    output.append(" freq = ");
    //output.append(to_string(frequency()));
    output.append("\n");
    return output;
}
