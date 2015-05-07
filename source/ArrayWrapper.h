
#ifndef __LST__ArrayWrapper__
#define __LST__ArrayWrapper__

#include "Source.h"
#include <vector>

class ArrayWrapper : public Source{

public:
    ArrayWrapper();
    
    //Source
    std::vector<double> const & out();
    void ResetVisitedStatus(); //reset before computing next buffer
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer);
    //end Source
    
    void RegisterArray(float * source, std::size_t length);
    
private:
    float * arraySource;
    std::size_t sourceLength;
    
    std::vector<double> outputBuffer;
    
    bool alreadyVisited;
};

#endif
