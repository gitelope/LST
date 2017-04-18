#ifndef WHITENOISE_H
#define WHITENOISE_H

#include <vector>
#include <random>
#include <memory>
#include "Source.hpp"

//uses Mersenne Twister from C++11 standard library

using SharedWhiteNoise = std::shared_ptr<class WhiteNoise>;

class WhiteNoise : public Source{
public:
    
	WhiteNoise();
    
    //Source
	void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
	
private:

    std::mt19937_64 mersenneTwister;
    std::uniform_real_distribution<double> uniformDistribution;
    
    std::vector<double> buffer;
};

#endif
