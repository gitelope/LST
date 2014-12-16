
#include "Mixer.h"

Mixer::Mixer(int framesPerBuffer)
:mSoundSources(),
mBuffer(framesPerBuffer,0),
mVisited(false)
{}
std::vector<double> const & Mixer::fillBuffer(size_t framesPerBuffer){
    if(!mVisited){
        ZeroBuffer();
        for(size_t i=0; i<mSoundSources.size(); i++){
            AddToBuffer(mSoundSources.at(i)->fillBuffer(framesPerBuffer),mGains.at(i));
        }
        mVisited = true;
    }
    return mBuffer;
}
void Mixer::ResetVisitedStatus(){
    if(mVisited){
        for(size_t i=0;i<mSoundSources.size(); i++){
            mSoundSources.at(i)->ResetVisitedStatus();
        }
        mVisited=false;
    }
}
void Mixer::AddSoundSource(std::shared_ptr<SoundSource> & source, double gain){
    mSoundSources.push_back(source);
    mGains.push_back(gain);
}

void Mixer::AddToBuffer(std::vector<double> const & v, double gain){
    for(size_t i=0; i < mBuffer.size(); i++){
        mBuffer.at(i) += gain*v.at(i);
    }
}
void Mixer::ZeroBuffer(){
    for(size_t i=0; i < mBuffer.size(); i++){
        mBuffer.at(i)=0;
    }
}
