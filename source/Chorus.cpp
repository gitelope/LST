
#include "Chorus.h"
#include "Source.h"
#include <cassert>
#include "Constant.h"
#include "LookupOscillator.h"
#include "Sum.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "WaveformGenerator.h"
#include <memory>
#include <iostream>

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



//Chorus

Chorus::Chorus()
:mixer(std::make_shared<Mixer>(1)),
multiTapDelay(std::make_shared<MultiTapDelay>()),
sampleRate(0),
framesPerBuffer(1),
outputBuffer(1)
{}

Chorus::Chorus(double sampleRate, std::size_t framesPerBuffer)
:mixer(std::make_shared<Mixer>(framesPerBuffer)),
multiTapDelay(std::make_shared<MultiTapDelay>()),
sampleRate(sampleRate),
framesPerBuffer(framesPerBuffer),
outputBuffer(this->framesPerBuffer)
{
    //indicate lowest frequency expected so that sine table is
    //sampled at one table sample per output sample
    const double lowestFrequency = 0.5;
    //total samples = sr * period = sr / f
    const size_t tableLength = ceil(sampleRate/lowestFrequency);
    
    auto writableTable = std::make_shared<WritableTable>(tableLength);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
    sineTable = std::shared_ptr<LookupTable>(writableTable);
}

std::vector<double> const & Chorus::out(){
    if(!alreadyVisited){
        outputBuffer = mixer->out();
        alreadyVisited = true;
    }
    return outputBuffer;
}
void Chorus::ResetVisitedStatus(){
    if(alreadyVisited){
        mixer->ResetVisitedStatus();
        alreadyVisited = false;
    }
}
void Chorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    //set sample rate
    //set frames per buffer
    //reset history
    //reset visited status
}
void Chorus::RegisterInput(std::shared_ptr<Source> & input){
    assert(multiTapDelay!=nullptr);
    multiTapDelay->RegisterSource(input);
}
void Chorus::CreateNewTap(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    assert(multiTapDelay!=nullptr);
    assert(mixer!=nullptr);
    assert(chorusDepth<=baseDelay);

    multiTapDelay->ReportDelayTapInSamples(baseDelay * 2. *sampleRate);
    
    SharedSource tapModulator =
    std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sampleRate,framesPerBuffer,sineTable);
    
    SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay,framesPerBuffer);
    
    SharedSource tapTimeInSeconds =
    std::make_shared<Sum>(baseTapLengthInSeconds,tapModulator,framesPerBuffer);
    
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
    std::make_shared<Sum>(baseTapLengthInSeconds,tapModulator,framesPerBuffer);
    
    SharedSource delayTap =
    std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds,
                                       framesPerBuffer, sampleRate);
    mixer->AddSource(delayTap,gain);
}

void Chorus::ClearDelayLine(){
    multiTapDelay->Reset();
}

void Chorus::SetSampleRate(double sampleRate){
    if(sampleRate!=this->sampleRate){
        this->sampleRate=sampleRate;
        //set sample rate for all members
        for(auto & eachTap : chorusTaps)
        {
            //eachTap->SetSampleRate(sampleRate);
        }
    }
}