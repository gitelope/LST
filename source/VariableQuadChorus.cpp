/*
#include "QuadChorusParameterInterpolation.h"

#include <cassert>
#include <memory>
#include <iostream>

#include "Source.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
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
    
    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?
    
    assert (lowestFrequency!=0);
    
    //initialize chorus
    
    //dry tap
    //gain, baseDelay(s), depth(s), frequency
    chorus->CreateNewTap(1.0, 0, 0, 0);
    
    //chorus taps
    const size_t tableSize = 4096;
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
        chorus->CreateNewTapWithWaveform(0, 0,  0,  0, waveform);
    }
    
    //these are old comments but not a bad idea to apply to custom waveforms (default sine with AddNewTap()). same thing with Chorus::AddNewTapWithWaveform()
    
    //resolution should be adjusted
    
    //indicate lowest frequency expected so that
    //sine table is sampled at one table sample
    //per output sample at that frequency
    
    //total samples = sr * period = sr / f
}

std::vector<double> const & VariableQuadChorus::out(){
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;
        assert(chorus!=nullptr);
        outputBuffer = chorus->out();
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

void VariableQuadChorus::RegisterInput(SharedSource & input){
    assert(chorus!=nullptr);
    chorus->RegisterInput(input);
}
void VariableQuadChorus::RegisterMasterGain(SharedSource & masterGain){
    assert(masterGain != nulllptr);
    chorus->RegisterMasterGain(masterGain);
}
void VariableQuadChorus::RegisterWetDryMix(SharedSource & mix){
    assert(mix != nullptr);
    //assert(mix <= 1);
    //assert(mix >= 0);
    
    //dry tap
    chorus->SetTapGain(0, 1. - mix);
    
    //chorus taps
    const double wetGain = (mix) / numTaps;
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapGain(n, wetGain);
    }
}
void VariableQuadChorus::RegisterDepth(double depth){
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapDepth(n, depth);
    }
}
void VariableQuadChorus::RegisterRate(double frequency){
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapFrequency(n, frequency);
    }
}
void VariableQuadChorus::RegisterBaseDelay(double delay){
    chorus->SetDelayLineLength(delay * 2.);
    
    //adjust the 4 "wet" taps only
    for(int n = 1; n <= numTaps; n++){
        chorus->SetTapDelay(n, delay);
    }
}
void VariableQuadChorus::SetDelayLineLength(double seconds){
    chorus->SetDelayLineLength(seconds);
}
void VariableQuadChorus::ResetHistory(){
    alreadyVisited=false;
}
*/