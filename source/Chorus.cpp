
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
:mixer(std::make_shared<Mixer>(0)),
multiTapDelay(std::make_shared<MultiTapDelay>(0)),
sampleRate(0),
framesPerBuffer(1),
lowestFrequency(0.5),
outputBuffer(1)
{
    GenerateSineTable(1);
}

Chorus::Chorus(double sampleRate, std::size_t framesPerBuffer, double lowestFrequency)
:mixer(std::make_shared<Mixer>(framesPerBuffer)),
//replace next line with
//multiTapDelay(std::make_shared<MultiTapDelay>(sampleRate)), ?
multiTapDelay(std::make_shared<MultiTapDelay>(1)),
sampleRate(sampleRate),
framesPerBuffer(framesPerBuffer),
lowestFrequency(lowestFrequency),
outputBuffer(this->framesPerBuffer)
{
    assert(sampleRate!=0);
    assert (lowestFrequency!=0);
    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency

    //total samples = sr * period = sr / f
    GenerateSineTable(ceil(sampleRate/lowestFrequency));
}
void Chorus::SetMasterGain(double masterGain){
    mixer->SetMasterGain(masterGain);
}
std::vector<double> const & Chorus::out(){
    if(!alreadyVisited){
        assert(mixer!=nullptr);
        assert(sineTable!=nullptr);
        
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
    
    //the mixer will call PrepareToPlay on the ChorusTaps
    mixer->PrepareToPlay(sampleRate, framesPerBuffer);
    
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
}
void Chorus::GenerateSineTable(std::size_t length){
    std::cout << "Chorus::GenerateSineTable(std::size_t length) called length " << length << std::endl;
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
    //preconditions
    assert(multiTapDelay!=nullptr);
    assert(mixer!=nullptr);
    assert(sineTable!=nullptr);
    
    assert(chorusDepth<=baseDelay);
    //assert(sampleRate!=0);
    
    //use MTD::ReportTapDelayInSeconds()?
    //multiTapDelay->ReportDelayTapInSamples(baseDelay * 2. * sampleRate);
    
    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);
    
    auto tap
    = std::make_shared<ChorusTap>(baseDelay, chorusDepth,
                                modulationFrequency, sineTable,
                                sampleRate, framesPerBuffer,
                                multiTapDelay);
    
    chorusTaps.push_back(tap);
    SharedSource ptrToBase(tap);
    mixer->AddSource(ptrToBase,gain);
}
void Chorus::SetDelayLineLength(double seconds){
    
    multiTapDelay->ReportDelayTapInSeconds(seconds);
    std::cout << "Chorus::SetDelayLineLength: multiTapDelay->ReportDelayTapInSeconds(seconds) called with " << seconds << " seconds." << std::endl;
    
    //assert(sampleRate!=0);
    //multiTapDelay->ReportDelayTapInSamples(seconds * sampleRate);
    //std::cout << "Chorus::SetDelayLineLength: multiTapDelay->ReportDelayTapInSamples(seconds * sampleRate) called with " << seconds*sampleRate << " samples." << std::endl;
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

void Chorus::SetTapGain(std::size_t tapNumber, double gain){
    assert(tapNumber<=chorusTaps.size());
    mixer->SetChannelGain(tapNumber, gain);
}
void Chorus::SetTapDelay(std::size_t tapNumber, double delay){
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber]->SetDelay(delay);
}
void Chorus::SetTapDepth(std::size_t tapNumber, double depth){
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber]->SetDepth(depth);
}
void Chorus::SetTapFrequency(std::size_t tapNumber, double frequency){
    assert(tapNumber<=chorusTaps.size());
    chorusTaps[tapNumber]->SetFrequency(frequency);
}
void Chorus::SetTap(std::size_t tapNumber, double gain, double delay, double depth, double frequency){
    assert(tapNumber<=chorusTaps.size());
    mixer->SetChannelGain(tapNumber, gain);
    chorusTaps[tapNumber]->Set(delay, depth, frequency);
}
void Chorus::ResetHistory(){
    multiTapDelay->Reset();
    alreadyVisited=false;
}