
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "SoundSource.h"

class MonoToStereo : public SoundSource{

public:    
	MonoToStereo(std::shared_ptr<SoundSource> & monoSource, int bufferCapacity);
	
    //SoundSource interface
    std::vector<double> const & fillBuffer(size_t frames);
    void ResetVisitedStatus();
    //end SoundSource
    
private:
    std::shared_ptr<SoundSource> source;
	std::vector<double> monoBuffer;
	std::vector<double> interlacedStereoBuffer;
    bool mVisited;
};

#endif
