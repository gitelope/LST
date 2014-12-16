
#include "MonoToStereo.h"

MonoToStereo::MonoToStereo(std::shared_ptr<SoundSource> & monoSource, int bufferCapacity)
:source(monoSource),
monoBuffer(bufferCapacity),
interlacedStereoBuffer(2*bufferCapacity),
mVisited(false)
{}

std::vector<double> const & MonoToStereo::fillBuffer(size_t frames){
    if(!mVisited){
        monoBuffer = source->fillBuffer(frames);
        for(size_t i=0; i<frames; i++){
            interlacedStereoBuffer[2*i+1]
            = interlacedStereoBuffer[2*i]
            = monoBuffer[i];
        }
        mVisited = true;
    }
    return interlacedStereoBuffer;
}

void MonoToStereo::ResetVisitedStatus(){
    if(mVisited){
        source->ResetVisitedStatus();
        mVisited = false;
    }
}
