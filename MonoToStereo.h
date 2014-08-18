
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include "SoundSource.h"

class MonoToStereo : public SoundSource{

public:    
	MonoToStereo(SoundSource * monoSource, int bufferCapacity);
	
    //SoundSource interface
    std::vector<double> const & fillBuffer(int frames);
    void ResetVisitedStatus();
    //end SoundSource
    
private:
	SoundSource * source;
	std::vector<double> monoBuffer;
	std::vector<double> interlacedStereoBuffer;
    bool mVisited;
};

#endif
