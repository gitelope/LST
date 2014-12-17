
#include "MonoToStereo.h"

MonoToStereo::MonoToStereo(std::shared_ptr<SoundSource> & monoSource, std::size_t bufferSize)
:source(monoSource),
monoBuffer(bufferSize),
interlacedStereoBuffer(2*bufferSize),
mVisited(false)
{}

std::vector<double> const & MonoToStereo::out(){
    if(!mVisited){
        monoBuffer = source->out();
        for(size_t i=0; i<monoBuffer.size(); i++){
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
