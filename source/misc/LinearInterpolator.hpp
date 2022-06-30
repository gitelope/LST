
#ifndef LST_LinearInterpolator_hpp
#define LST_LinearInterpolator_hpp

#include "../Source.hpp"

// THIS NEEDS REVISION:

// Every time say a slider changes, it sends
// its value here.
// That becomes the new target value.
// This value may be set multiple times between
// calls to out(), but only the last is retained.

// When out() is called, a linear ramp is
// generated from the last target value to the
// current target value. Then the current target
// value is stored as the last target value and
// will be used as the *beginning* of the next
// ramp.

// The ramp starts at the starting value.
// Its last value is endingValue - increment.
// It's assumed the next starting value will be
// equal to the current ending value at the start
// of the next frame.

namespace lst
{

class LinearInterpolator : public Source
{
public:
    
    LinearInterpolator (double startingValue, double maximumChangeUnitsPerSecond, double scale);
    
    void SetTargetValue (double value);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //
    
private:

    double nextValue, targetValue;
    double maximumChangeUnitsPerSecond;
    double maximumChangeUnitsPerSample;
    double scale;

    size_t lastSamplesRequested {0};

    std::vector<double> buffer;
};

} // namespace lst

#endif
