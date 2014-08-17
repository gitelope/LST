#ifndef WHITENOISE_H
#define WHITENOISE_H

#include "SoundSource.h"
#include "MersenneTwister.h"

class WhiteNoise : public SoundSource{
public:
    
	WhiteNoise(int framesPerBuffer);
    
    //SoundSource
	std::vector<double> const & fillBuffer(int length);
    void ResetVisitedStatus();
	
private:
    
    double amplitude();
    
	MTRand random;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
