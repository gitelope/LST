#ifndef MULTIPLIER_H
#define MULTIPLIER_H

#include "SoundSource.h"
#include <vector>
#include <memory>

class Multiplier : public SoundSource{
public:
    
	Multiplier(std::shared_ptr<SoundSource> & A,
               std::shared_ptr<SoundSource> & B,
               std::size_t framesPerBuffer);
    
    //SoundSource interface
	std::vector<double> const & out();
    void ResetVisitedStatus();
    //end SoundSource
    
private:
    
    std::shared_ptr<SoundSource> sourceA;
    std::shared_ptr<SoundSource> sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
    
	void Multiply(std::vector<double> const & A, std::vector<double> const & B);
};

#endif
