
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
        
        int i=0;
        for(auto const & eachSample : monoBuffer){
            interlacedStereoBuffer[2*i+1]
            = interlacedStereoBuffer[2*i]
            = eachSample;
            ++i;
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
