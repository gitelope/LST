
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise(std::size_t framesPerBuffer)
:mMersenneTwister(std::random_device{}()),
mUniformDistribution(-1,1),
mBuffer(framesPerBuffer),
mVisited(false)
{}

double WhiteNoise::amplitude(){
    return mUniformDistribution(mMersenneTwister);
}
std::vector<double> const & WhiteNoise::out(){
    if(!mVisited){
        for(auto & eachSample : mBuffer){
            eachSample=amplitude();
        }
        mVisited=true;
    }
    return mBuffer;
}
void WhiteNoise::ResetVisitedStatus(){
    mVisited=false;
}