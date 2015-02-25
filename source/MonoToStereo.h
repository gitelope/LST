
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "Source.h"

class MonoToStereo : public Source{

public:    
    MonoToStereo(SharedSource & monoSource, std::size_t bufferCapacity);
	
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
private:
    SharedSource source;
	std::vector<double> monoBuffer;
	std::vector<double> interlacedStereoBuffer;
    bool alreadyVisited;
};

#endif
