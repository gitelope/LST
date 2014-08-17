#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include <vector>
#include "SoundSource.h"

class Multiplier : public SoundSource{
public:
    
	Multiplier(SoundSource * A, SoundSource * B, int framesPerBuffer);
    
    //SoundSource interface
	std::vector<double> const & fillBuffer(int framesPerBuffer);
    void ResetVisitedStatus();
    //end SoundSource
    
private:
    
	SoundSource * sourceA;
	SoundSource * sourceB;
    std::vector<double> mBuffer;
    bool mVisited;
    
	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif
