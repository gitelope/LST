
#include "WhiteNoise.h"

WhiteNoise::WhiteNoise()
:mMersenneTwister(std::random_device{}()),
mUniformDistribution(-1,1),
alreadyVisited(false)
{}

std::vector<double> const & WhiteNoise::out( unsigned long long int time ){
    if(!alreadyVisited){
        alreadyVisited = true;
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
    alreadyVisited = false;
    buffer.resize(framesPerBuffer);
}