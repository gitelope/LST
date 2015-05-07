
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
    
    void LoadArray(float * source, std::size_t length);
    
private:
    std::vector<double> outputBuffer;
};

#endif
