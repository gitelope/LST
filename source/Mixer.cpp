
#include "Mixer.h"

Mixer::Mixer(std::size_t framesPerBuffer)
:mSoundSources(),
buffer(framesPerBuffer,0),
alreadyVisited(false)
{}
std::vector<double> const & Mixer::out(){
    if(!alreadyVisited){
        ZeroBuffer();
        for(std::size_t i=0; i<mSoundSources.size(); i++){
            AddToBuffer(mSoundSources.at(i)->out(),mGains.at(i));
        }
        alreadyVisited = true;
    }
    return buffer;
}
void Mixer::ResetVisitedStatus(){
    if(alreadyVisited){
        for(auto & eachSource : mSoundSources){
            eachSource->ResetVisitedStatus();
        }
        alreadyVisited=false;
    }
}
void Mixer::AddSoundSource(std::shared_ptr<SoundSource> & source, double gain){
    mSoundSources.push_back(source);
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
