
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "Source.h"
#include "BufferSizeObserver.h"

class MonoToStereo : public Source, public BufferSizeObserver{

public:    
    MonoToStereo(SharedSource & monoSource, std::size_t bufferSize);
	
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    //BufferSizeObserver
    void SetFramesPerBuffer(std::size_t) override;
    //end BufferSizeObserver
    
private:
    SharedSource source;
	std::vector<double> interlacedStereoBuffer;
    bool alreadyVisited;
};

#endif
