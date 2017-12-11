
#ifndef LST_WhiteNoise_hpp
#define LST_WhiteNoise_hpp

#include <random>
#include "Source.hpp"

// uses Mersenne Twister from C++11 standard library

class WhiteNoise : public lst::Source {
public:
    
	WhiteNoise();
    
    //Source
	void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
	
private:

    std::mt19937_64 mersenneTwister;
    std::uniform_real_distribution<double> uniformDistribution;
    
    std::vector<double> buffer;
};

#endif
