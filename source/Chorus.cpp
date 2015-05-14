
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
#include "ChorusTap.h"

Chorus::Chorus()
:mixer(std::make_shared<Mixer>(1)),
multiTapDelay(std::make_shared<MultiTapDelay>(1)),
sampleRate(0),
framesPerBuffer(1),
lowestFrequency(0.5),
outputBuffer(1)
{}

Chorus::Chorus(double sampleRate, std::size_t framesPerBuffer, double lowestFrequency)
:mixer(std::make_shared<Mixer>(framesPerBuffer)),
multiTapDelay(std::make_shared<MultiTapDelay>(1)),
sampleRate(sampleRate),
framesPerBuffer(framesPerBuffer),
lowestFrequency(lowestFrequency),
outputBuffer(this->framesPerBuffer)
{
    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency

    //total samples = sr * period = sr / f
    GenerateSineTable(ceil(sampleRate/lowestFrequency));
}

std::vector<double> const & Chorus::out(){
    std::cout << "Chorus address: " << this << std::endl;
    if(!alreadyVisited){
        assert(mixer!=nullptr);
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
    SetSampleRate(sampleRate);
    outputBuffer.resize(framesPerBuffer);
    ResetHistory();
    multiTapDelay->Reset();
    alreadyVisited=false;
    
    //handle children
    for(auto eachTap : chorusTaps)
    {
        eachTap.PrepareToPlay(sampleRate,framesPerBuffer);
    }
    mixer->PrepareToPlay(sampleRate, framesPerBuffer);
    
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
}
void Chorus::GenerateSineTable(std::size_t length){
    auto writableTable = std::make_shared<WritableTable>(length);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
    sineTable = std::shared_ptr<LookupTable>(writableTable);

}
void Chorus::SetSampleRate(double newSampleRate){
    if(newSampleRate!=sampleRate){
        sampleRate=newSampleRate;
        
        const std::size_t tableSize = ceil(sampleRate/lowestFrequency);
        GenerateSineTable(tableSize);
    }
}
void Chorus::RegisterInput(std::shared_ptr<Source> & input){
    assert(multiTapDelay!=nullptr);
    multiTapDelay->RegisterSource(input);
}
void Chorus::CreateNewTap(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    std::cout << "Chorus::CreateNewTap called" << std::endl;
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

void Chorus::ResetHistory(){
    multiTapDelay->Reset();
    alreadyVisited=false;
}