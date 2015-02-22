
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "Source.h"

class MonoToStereo : public Source{

public:    
    MonoToStereo(std::shared_ptr<Source> & monoSource, std::size_t bufferCapacity);
	
    //Source interface
    std::vector<double> const & out();
    void ResetVisitedStatus();
    //end Source
    
private:
    std::shared_ptr<Source> source;
	std::vector<double> monoBuffer;
	std::vector<double> interlacedStereoBuffer;
    bool alreadyVisited;
};

#endif
