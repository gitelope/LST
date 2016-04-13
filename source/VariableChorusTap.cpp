
#include "VariableChorusTap.h"
#include "VariableLookupOscillator.h"
#include "Source.h"
#include <iostream>

using std::cout;
using std::endl;

//pass in max delay time in seconds?
VariableChorusTap::VariableChorusTap(SharedSource & baseDelay, SharedSource & depth, SharedSource & modulationRate, SharedLookupTable & waveform, SharedMultiTapDelay & multitap)
:sampleRate(0),
multiTapDelay(multitap),
alreadyVisited(false),
prepared(false)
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
std::vector<double> const & VariableChorusTap::out( unsigned long long int time ){
    assert(multiTapDelay!=nullptr);
    assert(variableDelayTap!=nullptr);
    
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        outputBuffer = variableDelayTap->out(time);
    }
    return outputBuffer; //could I skip the middle man and just return variableDelayTap->out?
}
void VariableChorusTap::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        //vdt owns everything else directly or indirectly
        variableDelayTap->ResetVisitedStatus();
    }
}
void VariableChorusTap::PrepareToPlay(double newSampleRate, std::size_t framesPerBuffer){
    
    if(!prepared || newSampleRate != this->sampleRate || framesPerBuffer != outputBuffer.size()){
        alreadyVisited = false;
        prepared = true;
        
        sampleRate=newSampleRate;

        outputBuffer.resize(framesPerBuffer);
        assert(variableDelayTap != nullptr);
        variableDelayTap->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void VariableChorusTap::SetMaximumDelayInSeconds(double delayTime){
    assert(multiTapDelay!=nullptr);
    multiTapDelay->ReportDelayTapInSeconds(delayTime);
}
std::string VariableChorusTap::serialized(){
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
void VariableChorusTap::SetBaseDelay(SharedSource &  baseDelay){
    auto modulatorUpcast = SharedSource(modulator);
    modulatedTapLengthInSeconds->SetInputs(baseDelay, modulatorUpcast);
}
void VariableChorusTap::SetDepth(SharedSource & depth){
    modulator->SetAmpSource(depth);
}
void VariableChorusTap::SetFrequency(SharedSource & frequency){
    modulator->SetFrequencySource(frequency);
}
void VariableChorusTap::Set(SharedSource & delay, SharedSource & depth, SharedSource & frequency){
    SetBaseDelay(delay);
    SetDepth(depth);
    SetFrequency(frequency);
}