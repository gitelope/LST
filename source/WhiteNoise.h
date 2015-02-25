#ifndef WHITENOISE_H
#define WHITENOISE_H

#include <vector>
#include <random>
#include "Source.h"

//uses Mersenne Twister from C++11 standard library

class WhiteNoise : public Source{
public:
    
	WhiteNoise(std::size_t framesPerBuffer);
    
    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
	
private:
    
    double amplitude();
    
    //std::mt19937
    //is 64-bit mt overkill? is 32-bit any faster?
    std::mt19937_64 mMersenneTwister;
    std::uniform_real_distribution<double> mUniformDistribution;
    
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
