
#ifndef __LST__LinearInterpolator__
#define __LST__LinearInterpolator__

#include "Source.h"

// every time say a slider changes, it sends its
// value here. That becomes the new target value.
// This value may be set multiple times between
// calls to out(), but only the last is retained.
// when out() is called, a linear ramp is generated from
// the last target value to the current target value.
// Then the current target value is stored as the last
// target value and will be used as the *beginning* of
// the next ramp.

// the ramp starts at the starting value.
// its last value is endingValue - increment.
// it's assumed the next starting value will be equal to
// the current ending value at the start of the next frame.

using SharedLinearInterpolator = std::shared_ptr<class LinearInterpolator>;

class LinearInterpolator : public Source{
public:
    
    LinearInterpolator(double startingValue, double maximumChangeUnitsPerSecond);
    
    //Source interface
    std::vector<double> const & out( unsigned long long int time ); //render a buffer of sound
    void ResetVisitedStatus(); //reset before computing next buffer
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer);
    //

    void SetTargetValue(double value);
    
private:
    bool alreadyVisited;
    //bool prepared; //do I need this?
    //to what do I initialize these?
    double currentValue, targetValue,
    maximumChangeUnitsPerSecond,
    frameRate, framesPerBuffer;
    
    std::vector<double> buffer;
};

#endif /* defined(__LST__LinearInterpolator__) */
