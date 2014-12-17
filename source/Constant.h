
#ifndef CONSTANT_H
#define CONSTANT_H

#include <vector>
#include "SoundSource.h"

class Constant : public SoundSource{
public:
    
	Constant(double value, std::size_t framesPerBuffer);
	double value();
    
    //SoundSource
    std::vector<double> const & out();
    void ResetVisitedStatus();
    //end SoundSource
    
private:
    
	double mValue;
    std::vector<double> mBuffer;
};

#endif
