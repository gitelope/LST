
#ifndef LST_WhiteNoise_hpp
#define LST_WhiteNoise_hpp

#include <random>
#include "../Source.hpp"

// uses Mersenne Twister introduced with C++11 standard library

namespace lst
{

class WhiteNoise : public Source
{
public:
    
	WhiteNoise();
    
    //Source
	void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
	
private:

    std::mt19937_64 mersenneTwister;
    std::uniform_real_distribution<double> uniformDistribution;
    
    std::vector<double> buffer;
};

} // namespace lst

#endif
