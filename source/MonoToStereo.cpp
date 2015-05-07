
#include "MonoToStereo.h"
#include <cassert>

MonoToStereo::MonoToStereo(SharedSource & monoSource, std::size_t bufferSize)
:source(monoSource),
interlacedStereoBuffer(2*bufferSize),
alreadyVisited(false)
{}

std::vector<double> const & MonoToStereo::out(){
    if(!alreadyVisited){
        assert(source!=nullptr);
        auto monoBuffer = source->out();
        
        int i=0;
        for(auto const & eachSample : monoBuffer){
            interlacedStereoBuffer[2*i+1]
            = interlacedStereoBuffer[2*i]
            = eachSample;
            ++i;
        }
        alreadyVisited = true;
    }
    return interlacedStereoBuffer;
}

void MonoToStereo::ResetVisitedStatus(){
    if(alreadyVisited){
        source->ResetVisitedStatus();
        alreadyVisited = false;
    }
}
void MonoToStereo::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    interlacedStereoBuffer.resize(2*framesPerBuffer);
    alreadyVisited=false;
    source->PrepareToPlay(sampleRate, framesPerBuffer);
}
