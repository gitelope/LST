
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise(std::size_t framesPerBuffer)
:mMersenneTwister(std::random_device{}()),
mUniformDistribution(-1,1),
buffer(framesPerBuffer),
alreadyVisited(false)
{}

double WhiteNoise::amplitude(){
    return mUniformDistribution(mMersenneTwister);
}
std::vector<double> const & WhiteNoise::out(){
    if(!alreadyVisited){
        for(auto & eachSample : buffer){
            eachSample=amplitude();
        }
        alreadyVisited=true;
    }
    return buffer;
}
void WhiteNoise::ResetVisitedStatus(){
    alreadyVisited=false;
}
void WhiteNoise::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    buffer.resize(framesPerBuffer);
}