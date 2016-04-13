
#include "MonoToStereo.h"
#include <cassert>

MonoToStereo::MonoToStereo(SharedSource & monoSource)
:source(monoSource),
alreadyVisited(false),
prepared(false),
sampleRate(0)
{}

std::vector<double> const & MonoToStereo::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(source!=nullptr);
        auto monoBuffer = source->out(time);
        
        int i=0;
        for(auto const & eachSample : monoBuffer){
            interlacedStereoBuffer[2*i+1]
            = interlacedStereoBuffer[2*i]
            = eachSample;
            ++i;
        }
    }
    return interlacedStereoBuffer;
}

void MonoToStereo::ResetVisitedStatus(){
    if(alreadyVisited){
        alreadyVisited = false;
        source->ResetVisitedStatus();
    }
}
void MonoToStereo::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    if(!prepared || sampleRate != this->sampleRate || 2*framesPerBuffer != interlacedStereoBuffer.size()){
        prepared = true;
        alreadyVisited=false;
        this->sampleRate = sampleRate;
        interlacedStereoBuffer.resize(2*framesPerBuffer);
        assert(source != nullptr);
        source->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
