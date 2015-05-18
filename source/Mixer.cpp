
#include "Mixer.h"
#include <cassert>

Mixer::Mixer(std::size_t framesPerBuffer)
:soundSources(),
buffer(framesPerBuffer,0),
alreadyVisited(false)
{}

void Mixer::SetGain(std::size_t channel, double gain){
    assert(channel<=mGains.size() && mGains.size()==soundSources.size());
    mGains[channel] = gain;
}

std::vector<double> const & Mixer::out(){
    if(!alreadyVisited){
        ZeroBuffer();
        for(std::size_t i=0; i<soundSources.size(); i++){
            AddToBuffer(soundSources.at(i)->out(),mGains.at(i));
        }
        alreadyVisited = true;
    }
    return buffer;
}
void Mixer::ResetVisitedStatus(){
    if(alreadyVisited){
        for(auto & eachSource : soundSources){
            eachSource->ResetVisitedStatus();
        }
        alreadyVisited=false;
    }
}
void Mixer::AddSource(SharedSource & source, double gain){
    soundSources.push_back(source);
    mGains.push_back(gain);
}

void Mixer::AddToBuffer(std::vector<double> const & v, double gain){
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
    buffer.resize(framesPerBuffer);
    alreadyVisited=false;
    for(auto eachSource : soundSources){
        eachSource->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
