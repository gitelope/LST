
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise(int framesPerBuffer){
    mBuffer = std::vector<double>(framesPerBuffer,0);
    random = MTRand();
    mVisited = false;
}
double WhiteNoise::amplitude(){
    return random.rand(2.0) - 1.0;
}
std::vector<double> const & WhiteNoise::fillBuffer(int length){
    if(!mVisited){
        for (std::vector<double>::iterator buffIt = mBuffer.begin(); buffIt!=mBuffer.end(); ++buffIt) {
            *buffIt=amplitude();
        }
        mVisited=true;
    }
    
    return mBuffer;
}
void WhiteNoise::ResetVisitedStatus(){
    mVisited=false;
}