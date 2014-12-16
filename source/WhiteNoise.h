#ifndef WHITENOISE_H
#define WHITENOISE_H

#include <vector>
#include <random>
#include "SoundSource.h"

//uses Mersenne Twister from C++11 standard library

class WhiteNoise : public SoundSource{
public:
    
	WhiteNoise(int framesPerBuffer);
    
    //SoundSource
	std::vector<double> const & fillBuffer(size_t length);
    void ResetVisitedStatus();
	
private:
    
    double amplitude();
    
    //std::mt19937
    //is 64-bit mt overkill? is 32-bit any faster?
    std::mt19937_64 mTwister64{std::random_device{}()};
    std::uniform_real_distribution<double> mUniformDistribution{-1,1};
    
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
