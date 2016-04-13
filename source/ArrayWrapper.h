
#ifndef __LST__ArrayWrapper__
#define __LST__ArrayWrapper__

#include "Source.h"
#include <vector>

//this exists for JUCE interoperability
//if not given an input array during the current tick,
//it will zero out the stale buffer before returning.

using SharedArrayWrapper = std::shared_ptr<class ArrayWrapper>;

class ArrayWrapper : public Source{

public:
    ArrayWrapper();
    
    //Source
    std::vector<double> const & out(unsigned long long int time);
    void ResetVisitedStatus(); //reset before computing next buffer
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer);
    //end Source
    
    void LoadArray(float const * source, std::size_t length);
    
private:
    bool alreadyVisited;
    std::vector<double> outputBuffer;
};

#endif
