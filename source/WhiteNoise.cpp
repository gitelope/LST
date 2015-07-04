
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise()
:mMersenneTwister(std::random_device{}()),
mUniformDistribution(-1,1),
alreadyVisited(false),
prepared(false)
{}

std::vector<double> const & WhiteNoise::out(){
    if(!alreadyVisited){
        alreadyVisited = true;
        prepared = false;
        for(auto & eachSample : buffer){
            eachSample=mUniformDistribution(mMersenneTwister);
        }
    }
    return buffer;
}
void WhiteNoise::ResetVisitedStatus(){
    alreadyVisited=false;
}
void WhiteNoise::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer){
    prepared = true;
    alreadyVisited = false;
    buffer.resize(framesPerBuffer);
}