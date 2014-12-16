#ifndef ADDER_H
#define ADDER_H

#include <vector>
#include <memory>
#include "SoundSource.h"

class Adder :  public SoundSource{
public:
	
    Adder(std::shared_ptr<SoundSource> & A,
          std::shared_ptr<SoundSource> & B,
          int framesPerBuffer);
	std::vector<double> const & fillBuffer(size_t framesPerBuffer);
    void ResetVisitedStatus();

private:
	
    void Add(std::vector<double> const & A, std::vector<double> const & B);
    
    std::shared_ptr<SoundSource> sourceA;
    std::shared_ptr<SoundSource> sourceB;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
