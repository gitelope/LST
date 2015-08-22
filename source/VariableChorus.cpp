//
//
//#include "VariableChorus.h"
//#include "Source.h"
//#include <cassert>
//#include "Constant.h"
//#include "LookupOscillator.h"
//#include "Add.h"
//#include "MultiTapDelay.h"
//#include "VariableDelayTap.h"
//#include "WaveformGenerator.h"
//#include <memory>
//#include <iostream>
//#include <string>
//#include "ChorusTap.h"
//
//using std::cout;
//using std::endl;
//
//VariableChorus::VariableChorus(double lowestFrequency)
//:mixer(std::make_shared<VariableMixer>()),
//multiTapDelay(std::make_shared<MultiTapDelay>()),
//alreadyVisited(false),
//prepared(false),
//sineTable(std::make_shared<WritableTable>()),
//sampleRate(0),
//lowestFrequency(lowestFrequency)
//{
//    assert (lowestFrequency!=0);
//    
//    //indicate lowest frequency expected so that
//    //sine table is sampled at one table sample
//    //per output sample at that frequency
//    
//    //total samples = sr * period = sr / f
//}
//void VariableChorus::SetMasterGain(SharedSource & masterGain){
//    mixer->SetMasterGain(masterGain);
//}
//std::vector<double> const & VariableChorus::out()
//{
//    if(!alreadyVisited)
//    {
//        alreadyVisited = true;
//        prepared = false;
//        assert(mixer!=nullptr);
//        assert(sineTable!=nullptr); //do i need this out here?
//        
//        outputBuffer = mixer->out();
//    }
//    return outputBuffer;
//}
//void VariableChorus::ResetVisitedStatus(){
//    if(alreadyVisited){
//        alreadyVisited = false;
//        mixer->ResetVisitedStatus();
//    }
//}
//void VariableChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
//    cout << serialized() << endl;
//    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != outputBuffer.size()){
//        prepared = true;
//        ResetHistory();
//        SetSampleRate(sampleRate);
//        outputBuffer.resize(framesPerBuffer);
//        
//        //handle children
//        
//        //the mixer will call PrepareToPlay on the ChorusTaps
//        mixer->PrepareToPlay(sampleRate, framesPerBuffer);
//        
//        multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
//    }
//}
//void VariableChorus::GenerateSineTable(std::size_t length){
//    sineTable->Resize(length);
//    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
//}
//void VariableChorus::SetSampleRate(double newSampleRate){
//    if(newSampleRate!=sampleRate){
//        sampleRate=newSampleRate;
//        //total samples = sr * period = sr / f
//        assert(lowestFrequency!=0);
//        const std::size_t tableSize = ceil(sampleRate/lowestFrequency);
//        GenerateSineTable(tableSize);
//    }
//}
//void VariableChorus::SetInput(SharedSource & input){
//    assert(multiTapDelay!=nullptr);
//    multiTapDelay->RegisterSource(input);
//}
//void VariableChorus::SetDelayLineLength(double seconds){
//    multiTapDelay->ReportDelayTapInSeconds(seconds);
//}
//void VariableChorus::CreateNewTap(SharedSource & gain, SharedSource & baseDelay/*seconds*/, SharedSource & depth/*seconds*/, SharedSource & modulationRate/*Hz*/)
//{
//    //preconditions
//    assert(multiTapDelay!=nullptr);
//    assert(mixer!=nullptr);
//    assert(sineTable!=nullptr);
//    
//    //assert(depth<=baseDelay);
//    
//    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);
//    
//    SharedLookupTable sineTableUpcast(sineTable);
//    
//    auto tap
//    = std::make_shared<ChorusTap>(baseDelay,
//                                  depth,
//                                  modulationRate,
//                                  sineTableUpcast,
//                                  multiTapDelay);
//    
//    chorusTaps.push_back(tap);
//    SharedSource ptrToBase(tap);
//    mixer->AddSource(ptrToBase,gain);
//}
//void VariableChorus::CreateNewTapWithWaveform(SharedSource &  gain, SharedSource & baseDelay/*seconds*/, SharedSource & depth/*seconds*/, SharedSource & modulationRate/*Hz*/, SharedLookupTable & waveform)
//{
//    //preconditions
//    assert(multiTapDelay!=nullptr);
//    assert(mixer!=nullptr);
//    assert(waveform!=nullptr);
//    
//    //assert(depth<=baseDelay);
//    
//    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.);
//    
//    SharedLookupTable lookupTableUpcast(waveform);
//    
//    auto tap
//    = std::make_shared<ChorusTap>(baseDelay,
//                                  depth,
//                                  modulationRate,
//                                  lookupTableUpcast,
//                                  multiTapDelay);
//    
//    chorusTaps.push_back(tap);
//    SharedSource ptrToBase(tap);
//    mixer->AddSource(ptrToBase,gain);
//}
//void VariableChorus::SetTapGain(std::size_t tapNumber, SharedSource & gain){
//    assert(tapNumber<=chorusTaps.size());
//    mixer->SetChannelGain(tapNumber, gain);
//}
//void VariableChorus::SetTapDelay(std::size_t tapNumber, SharedSource & delay){
//    assert(tapNumber<=chorusTaps.size());
//    chorusTaps[tapNumber]->SetDelay(delay);
//}
//void VariableChorus::SetTapDepth(std::size_t tapNumber, SharedSource & depth){
//    assert(tapNumber<=chorusTaps.size());
//    chorusTaps[tapNumber]->SetDepth(depth);
//}
//void VariableChorus::SetTapFrequency(std::size_t tapNumber, SharedSource & frequency){
//    assert(tapNumber<=chorusTaps.size());
//    chorusTaps[tapNumber]->SetFrequency(frequency);
//}
//void VariableChorus::SetTap(std::size_t tapNumber, SharedSource & gain, SharedSource & delay, SharedSource & depth, SharedSource & frequency){
//    assert(tapNumber<=chorusTaps.size());
//    mixer->SetChannelGain(tapNumber, gain);
//    chorusTaps[tapNumber]->Set(delay, depth, frequency);
//}
//void VariableChorus::ResetHistory(){
//    alreadyVisited=false;
//    multiTapDelay->Reset();
//}
//std::string VariableChorus::serialized(){
//    std::string output = "VariableChorus\n";
//    std::size_t i = 0;
//    for(auto const & eachTap : chorusTaps){
//        output.append(std::to_string(i++)+" ");
//        output.append(eachTap->serialized());
//    }
//    return output;
//}