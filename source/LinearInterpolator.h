
#ifndef __LST__LinearInterpolator__
#define __LST__LinearInterpolator__

#include "Source.hpp"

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

class LinearInterpolator : public Source {

public:
    
    LinearInterpolator(double startingValue, double maximumChangeUnitsPerSecond);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //

    void SetTargetValue(double value);
    
private:

    double currentValue, targetValue,
    maximumChangeUnitsPerSecond,
    frameRate, framesPerBuffer;

    std::vector<double> buffer;
};

#endif
