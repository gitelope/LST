
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise(std::size_t framesPerBuffer)
:mMersenneTwister(std::random_device{}()),
mUniformDistribution(-1,1),
buffer(framesPerBuffer),
alreadyVisited(false)
{}

std::vector<double> const & WhiteNoise::out(){
    if(!alreadyVisited){
        for(auto & eachSample : buffer){
            eachSample=mUniformDistribution(mMersenneTwister);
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
    alreadyVisited=false;
}