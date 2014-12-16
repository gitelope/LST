
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise(int framesPerBuffer){
    mBuffer = std::vector<double>(framesPerBuffer,0);
    mVisited = false;
}
double WhiteNoise::amplitude(){
    return mUniformDistribution(mTwister64);
}
std::vector<double> const & WhiteNoise::fillBuffer(size_t length){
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