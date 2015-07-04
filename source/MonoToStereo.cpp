
#include "MonoToStereo.h"
#include <cassert>

MonoToStereo::MonoToStereo(SharedSource & monoSource)
:source(monoSource),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> const & MonoToStereo::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        assert(source!=nullptr);
        auto monoBuffer = source->out();
        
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
    prepared = true;
    alreadyVisited=false;
    interlacedStereoBuffer.resize(2*framesPerBuffer);
    source->PrepareToPlay(sampleRate, framesPerBuffer);
}
