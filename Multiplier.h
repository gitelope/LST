#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include <vector>
#include "SoundSource.h"

class Multiplier : public SoundSource{
public:
    
	Multiplier(SoundSource * A, SoundSource * B, int framesPerBuffer);
    
    //SoundSource
	std::vector<double> & fillBuffer(int framesPerBuffer);
    void ResetVisitedStatus();

private:
    
	SoundSource * sourceA;
	SoundSource * sourceB;
    std::vector<double> mBuffer;
    bool mVisited;
    
	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif
