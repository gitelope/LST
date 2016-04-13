
#include "VariableQuadChorus.h"

#include <cassert>
#include <memory>
#include <iostream>

#include "Source.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "Subtract.h"
#include "Multiply.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "WaveformGenerator.h"
#include "ChorusTap.h"
#include "Chorus.h"

using std::cout;
using std::endl;

VariableQuadChorus::VariableQuadChorus(double lowestFrequency)
:chorus(std::make_shared<VariableChorus>(lowestFrequency)),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{
    
    //would be nice not to have to choose table size before PrepareToPlay
    const size_t tableSize = 4096;

    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?
    
    assert (lowestFrequency!=0);
    
    //initialize chorus
    SharedSource zero = std::make_shared<Constant>(0);
    SharedSource one = std::make_shared<Constant>(1);
    
    //dry tap
    //gain, baseDelay(s), depth(s), frequency
    chorus->CreateNewTap(one, zero, zero, zero);
    
    //chorus taps
    const std::vector<WaveformGenerator::Shapes> waveShapes =
    {
        WaveformGenerator::Shapes::SINE,
        WaveformGenerator::Shapes::INVERTED_SINE,
        WaveformGenerator::Shapes::COSINE,
        WaveformGenerator::Shapes::INVERTED_COSINE
    };
    
    for(WaveformGenerator::Shapes eachWaveShape : waveShapes)
    {
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(eachWaveShape, writableTable);
        auto waveform = SharedLookupTable(writableTable);
        chorus->CreateNewTapWithWaveform(zero, zero,  zero, zero, waveform);
    }
    
    //these are old comments but not a bad idea to apply to custom waveforms (default sine with AddNewTap()). same thing with Chorus::AddNewTapWithWaveform()
    
    //resolution should be adjusted
    
    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency
    
    //total samples = sr * period = sr / f
}

std::vector<double> const & VariableQuadChorus::out( unsigned long long int time ){
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;
        assert(chorus!=nullptr);
        outputBuffer = chorus->out(time);
    }
    return outputBuffer;
}
void VariableQuadChorus::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        chorus->ResetVisitedStatus();
    }
}
void VariableQuadChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != outputBuffer.size()){
        prepared = true;
        ResetHistory();
        this->sampleRate = sampleRate;
        outputBuffer.resize(framesPerBuffer);
        
        //handle child
        chorus->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}

void VariableQuadChorus::SetInput(SharedSource & input){
    assert(chorus!=nullptr);
    chorus->SetInput(input);
}
void VariableQuadChorus::SetMasterGain(SharedSource & masterGain){
    assert(masterGain != nullptr);
    chorus->SetMasterGain(masterGain);
}
void VariableQuadChorus::SetWetDryMix(SharedSource & mix){
    assert(mix != nullptr);
    //assert(mix <= 1);
    //assert(mix >= 0);
    
    //dry tap
    SharedSource one = std::make_shared<Constant>(1);
    SharedSource dryGain = std::make_shared<Subtract>(one,mix);
    chorus->SetTapGain(0, dryGain);
    
    //chorus taps
    SharedSource multiplier = std::make_shared<Constant>(1./numTaps);
    SharedSource wetGain = std::make_shared<Multiply>(mix,multiplier);
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapGain(n, wetGain);
    }
}
void VariableQuadChorus::SetDepth(SharedSource & depth){
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapDepth(n, depth);
    }
}
void VariableQuadChorus::SetRate(SharedSource &  frequency){
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapFrequency(n, frequency);
    }
}
void VariableQuadChorus::SetBaseDelay(SharedSource &  delay){
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapDelay(n, delay);
    }
}
void VariableQuadChorus::RequestDelayLineLength(double seconds){
    chorus->RequestDelayLineLength(seconds);
}
void VariableQuadChorus::ResetHistory(){
    alreadyVisited=false;
}