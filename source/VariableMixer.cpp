
#include "VariableMixer.h"
#include "Constant.h"
#include <cassert>

VariableMixer::VariableMixer()
:alreadyVisited(false),
prepared(false),
sampleRate(0),
masterGain(std::make_shared<Constant>(1.)),
soundSources() //do I need this?
{}

//VariableMixer::VariableMixer(SharedSource & masterGain)
//:masterGain(masterGain),
//sampleRate(0),
//soundSources(), //do I need this?
//alreadyVisited(false),
//prepared(false)
//{}

void VariableMixer::AddSource(SharedSource & source, SharedSource & gain){
    assert(source != nullptr);
    assert(gain != nullptr);
    soundSources.push_back(source);
    gains.push_back(gain);
}
void VariableMixer::SetMasterGain(SharedSource & masterGain){
    assert(masterGain != nullptr);
    this->masterGain = masterGain;
}
void VariableMixer::SetChannelGain(size_t channel, SharedSource & gain){
    assert(channel <= gains.size() && gains.size()==soundSources.size());
        gains[channel] = gain;
}
std::vector<double> const & VariableMixer::out( unsigned long long int time ){
    assert(gains.size() == soundSources.size());
    assert(masterGain!=nullptr);
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        ZeroBuffer();
        auto const masterGainOut = masterGain->out(time);
        for(std::size_t i=0; i<soundSources.size(); i++){
            AddToBuffer(soundSources.at(i)->out(time),gains.at(i)->out(time),masterGainOut);
        }
    }
    return buffer;
}
void VariableMixer::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        for(auto & eachSource : soundSources){
            eachSource->ResetVisitedStatus();
        }
        for(auto & eachGain : gains){
            eachGain->ResetVisitedStatus();
        }
        masterGain->ResetVisitedStatus();
    }
}


void VariableMixer::AddToBuffer(std::vector<double> const & signal, std::vector<double> const & channelGain, std::vector<double> const &  masterGain){
    for(std::size_t i=0; i < buffer.size(); i++){
        buffer.at(i) +=  masterGain[i] * channelGain[i] * signal[i];
    }
}
void VariableMixer::ZeroBuffer(){
    for(auto & eachSample : buffer){
        eachSample=0;
    }
}
void VariableMixer::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        for(auto eachSource : soundSources){
            assert(eachSource != nullptr);
            eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
        }
        for(auto eachGain : gains){
            assert(eachGain != nullptr);
            eachGain->PrepareToPlay(sampleRate, framesPerBuffer);
        }
        assert(masterGain != nullptr);
        masterGain->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
