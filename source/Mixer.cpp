
#include "Mixer.h"
#include <cassert>

Mixer::Mixer(double masterGain)
:masterGain(masterGain),
soundSources(),
alreadyVisited(false),
prepared(false)
{}

void Mixer::SetChannelGain(std::size_t channel, double gain){
    assert(channel<=mGains.size() && mGains.size()==soundSources.size());
    mGains[channel] = gain;
}
void Mixer::SetMasterGain(double gain){
    masterGain=gain;
}
std::vector<double> const & Mixer::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        ZeroBuffer();
        for(std::size_t i=0; i<soundSources.size(); i++){
            AddToBuffer(soundSources.at(i)->out(),mGains.at(i));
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
    mGains.push_back(gain);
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
    alreadyVisited=false;
    prepared = true;
    buffer.resize(framesPerBuffer);
    for(auto eachSource : soundSources){
        eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
