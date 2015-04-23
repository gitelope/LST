//
//  ChorusTap.cpp
//  LST
//
//  Created by David Adams on 4/23/15.
//
//

#include "ChorusTap.h"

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
    std::make_shared<Sum>(baseTapLengthInSecondsUpcast, modulatorUpcast, framesPerBuffer);
    
    auto modulatedTapLengthInSecondsUpcast = SharedSource(modulatedTapLengthInSeconds);
    
    variableDelayTap = std::make_shared<VariableDelayTap>(multiTapDelay,
                                                          modulatedTapLengthInSecondsUpcast,
                                                          framesPerBuffer, sampleRate);
}
std::vector<double> const & ChorusTap::out(){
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
void ChorusTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    //set sample rate
    //set frames per buffer
    //reset history
    //reset visited status
}
//const double baseDelay = 0.05; //seconds
//const double chorusDepth = 0.0002; //seconds
//const double modulationFrequency = 4.9; //Hz