
#include "Mixer.h"
#include <cassert>

Mixer::Mixer()
:masterGain(1),
sampleRate(0),
soundSources(), //do I need this?
alreadyVisited(false),
prepared(false)
{}

Mixer::Mixer(double masterGain)
:masterGain(masterGain),
sampleRate(0),
soundSources(), //do I need this?
alreadyVisited(false),
prepared(false)
{}

void Mixer::SetChannelGain(std::size_t channel, double gain){
    assert(channel<=gains.size() && gains.size()==soundSources.size());
    gains[channel] = gain;
}
void Mixer::SetMasterGain(double gain){
    masterGain=gain;
}
std::vector<double> const & Mixer::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        ZeroBuffer();
        for(std::size_t i=0; i<soundSources.size(); i++){
            AddToBuffer(soundSources.at(i)->out(time),gains.at(i));
        }
    }
    return buffer;
}
void Mixer::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited=false;
        for(auto & eachSource : soundSources){
            eachSource->ResetVisitedStatus();
        }
    }
}
void Mixer::AddSource(SharedSource & source, double gain){
    soundSources.push_back(source);
    gains.push_back(gain);
}

void Mixer::AddToBuffer(std::vector<double> const & v, double channelGain){
    const double gain = masterGain * channelGain;
    for(std::size_t i=0; i < buffer.size(); i++){
        buffer.at(i) += gain * v.at(i);
    }
}
void Mixer::ZeroBuffer(){
    for(auto & eachSample : buffer){
        eachSample=0;
    }
}
void Mixer::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size()){
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        for(auto eachSource : soundSources){
            assert(eachSource != nullptr);
            eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
        }
    }
}
