#ifndef WHITENOISE_H
#define WHITENOISE_H

#include <vector>
#include <random>
#include <memory>
#include "Source.h"

//uses Mersenne Twister from C++11 standard library

using SharedWhiteNoise = std::shared_ptr<class WhiteNoise>;

class WhiteNoise : public Source{
public:
    
	WhiteNoise();
    
    //Source
	std::vector<double> const & out( unsigned long long int time ) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
	
private:

    std::mt19937_64 mMersenneTwister;
    std::uniform_real_distribution<double> mUniformDistribution;
    
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
