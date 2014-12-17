
#include "Mixer.h"

Mixer::Mixer(std::size_t framesPerBuffer)
:mSoundSources(),
mBuffer(framesPerBuffer,0),
mVisited(false)
{}
std::vector<double> const & Mixer::out(){
    if(!mVisited){
        ZeroBuffer();
        for(std::size_t i=0; i<mSoundSources.size(); i++){
            AddToBuffer(mSoundSources.at(i)->out(),mGains.at(i));
        }
        mVisited = true;
    }
    return mBuffer;
}
void Mixer::ResetVisitedStatus(){
    if(mVisited){
        for(auto & eachSource : mSoundSources){
            eachSource->ResetVisitedStatus();
        }
        mVisited=false;
    }
}
void Mixer::AddSoundSource(std::shared_ptr<SoundSource> & source, double gain){
    mSoundSources.push_back(source);
    mGains.push_back(gain);
}

void Mixer::AddToBuffer(std::vector<double> const & v, double gain){
    for(std::size_t i=0; i < mBuffer.size(); i++){
        mBuffer.at(i) += gain * v.at(i);
    }
}
void Mixer::ZeroBuffer(){
    for(auto & eachSample : mBuffer){
        eachSample=0;
    }
}
