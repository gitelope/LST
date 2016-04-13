
#include "Chorus.h"
#include "Source.h"
#include <cassert>
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "WaveformGenerator.h"
#include <memory>
#include <iostream>
#include <string>
#include "ChorusTap.h"

using std::cout;
using std::endl;

Chorus::Chorus(double lowestFrequency)
:mixer(std::make_shared<Mixer>()),
multiTapDelay(std::make_shared<MultiTapDelay>()),
alreadyVisited(false),
prepared(false),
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
std::vector<double> const & Chorus::out( unsigned long long int time )
{
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;
        assert(mixer!=nullptr);
        assert(sineTable!=nullptr); //do i need this out here?
        
        outputBuffer = mixer->out( time );
    }
    return outputBuffer;
}
void Chorus::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        mixer->ResetVisitedStatus();
    }
}
void Chorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    cout << serialized() << endl;
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != outputBuffer.size()){
        prepared = true;
        ResetHistory();
        SetSampleRate(sampleRate);
        outputBuffer.resize(framesPerBuffer);
        
        //handle children
        
        //the mixer will call PrepareToPlay on the ChorusTaps
        mixer->PrepareToPlay(sampleRate, framesPerBuffer);
        
        multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
void Chorus::GenerateSineTable(std::size_t length){
    sineTable->Resize(length);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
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
void Chorus::RegisterInput(SharedSource & input){
    assert(multiTapDelay!=nullptr);
    multiTapDelay->RegisterSource(input);
}
void Chorus::SetDelayLineLength(double seconds){
    multiTapDelay->ReportDelayTapInSeconds(seconds);
}
void Chorus::CreateNewTap(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    //preconditions
    assert(multiTapDelay!=nullptr);
    assert(mixer!=nullptr);
    assert(sineTable!=nullptr);
    assert(chorusDepth<=baseDelay);

    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);

    SharedLookupTable sineTableUpcast(sineTable);
    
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
void Chorus::CreateNewTapWithWaveform(double gain, double baseDelay/*seconds*/, double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/, SharedLookupTable & waveform)
{
    //preconditions
    assert(multiTapDelay!=nullptr);
    assert(mixer!=nullptr);
    assert(waveform!=nullptr);
    assert(chorusDepth<=baseDelay);
    
    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);
    
    SharedLookupTable lookupTableUpcast(waveform);
    
    auto tap
    = std::make_shared<ChorusTap>(baseDelay,
                                  chorusDepth,
                                  modulationFrequency,
                                  lookupTableUpcast,
                                  multiTapDelay);
    
    chorusTaps.push_back(tap);
    SharedSource ptrToBase(tap);
    mixer->AddSource(ptrToBase,gain);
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
    alreadyVisited=false;
    multiTapDelay->Reset();
}
std::string Chorus::serialized(){
    std::string output = "Chorus\n";
    std::size_t i = 0;
    for(auto const & eachTap : chorusTaps){
        output.append(std::to_string(i++)+" ");
        output.append(eachTap->serialized());
    }
    return output;
}