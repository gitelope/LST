
#include "MonoToStereo.h"

MonoToStereo::MonoToStereo(SoundSource * monoSource, int bufferCapacity){
    source = monoSource;
    monoBuffer = std::vector<double>(bufferCapacity);
    interlacedStereoBuffer = std::vector<double>(2*bufferCapacity);
    mVisited = false;
}
std::vector<double> const & MonoToStereo::fillBuffer(int frames){
    if(!mVisited){
        monoBuffer = source->fillBuffer(frames);
        for(int i=0; i<frames; i++){
            interlacedStereoBuffer[2*i+1]=interlacedStereoBuffer[2*i]=monoBuffer[i];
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