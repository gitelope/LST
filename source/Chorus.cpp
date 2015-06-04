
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

using std::cout;
using std::endl;

Chorus::Chorus(double lowestFrequency)
:mixer(std::make_shared<Mixer>()),
multiTapDelay(std::make_shared<MultiTapDelay>()),
alreadyVisited(false),
sineTable(std::make_shared<WritableTable>()),
sampleRate(0),
lowestFrequency(lowestFrequency)
{
    assert (lowestFrequency!=0);

    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency
    
    //total samples = sr * period = sr / f
}
void Chorus::SetMasterGain(double masterGain){
    mixer->SetMasterGain(masterGain);
}
std::vector<double> const & Chorus::out()
{
    if(!alreadyVisited)
    {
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
    //cout << "Chorus::GenerateSineTable(std::size_t length) called with length " << length << endl;
    //cout << "before generation, sineTable adress = " << sineTable << endl;
    sineTable->Resize(length);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
    //cout << "sineTable->length(): " << sineTable->length();
    //cout << ", after generation sineTable adress: " << sineTable << endl;
}
void Chorus::SetSampleRate(double newSampleRate){
    if(newSampleRate!=sampleRate){
        sampleRate=newSampleRate;
        //total samples = sr * period = sr / f
        assert(lowestFrequency!=0);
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

    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);

    std::shared_ptr<LookupTable> sineTableUpcast(sineTable);
    
    auto tap
    = std::make_shared<ChorusTap>(baseDelay,
                                  chorusDepth,
                                  modulationFrequency,
                                  sineTableUpcast,
                                  multiTapDelay);

    chorusTaps.push_back(tap);
    SharedSource ptrToBase(tap);
    mixer->AddSource(ptrToBase,gain);
}
void Chorus::SetDelayLineLength(double seconds){
    multiTapDelay->ReportDelayTapInSeconds(seconds);
    //std::cout << "Chorus::SetDelayLineLength: multiTapDelay->ReportDelayTapInSeconds(seconds) called with " << seconds << " seconds." << std::endl;
}
//void Chorus::CreateNewTapWithWaveform(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/, std::shared_ptr<LookupTable> & waveform)
//{
//    //preconditions
//    assert(multiTapDelay!=nullptr);
//    assert(mixer!=nullptr);
//    assert(sineTable!=nullptr);
//    assert(chorusDepth<=baseDelay);
//    
//    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);
//    
//    SharedSource tapModulator
//    = std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,waveform);
//    
//    SharedSource baseTapLengthInSeconds
//    = std::make_shared<Constant>(baseDelay);
//    
//    SharedSource tapTimeInSeconds
//    = std::make_shared<Sum>(baseTapLengthInSeconds,tapModulator);
//    
//    SharedSource delayTap
//    = std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
//    
//    mixer->AddSource(delayTap,gain);
//}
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