#ifndef ADDER_H
#define ADDER_H

#include <vector>
#include "SoundSource.h"

class Adder :  public SoundSource{
public:
	
    Adder(SoundSource & A, SoundSource & B, int framesPerBuffer);
	std::vector<double> const & fillBuffer(int framesPerBuffer);
    void ResetVisitedStatus();

private:
	
    void Add(std::vector<double> const & A, std::vector<double> const & B);
    
	SoundSource* sourceA;
	SoundSource* sourceB;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
