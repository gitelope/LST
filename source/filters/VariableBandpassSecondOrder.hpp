
#ifndef LST_VariableBandpassSecondOrder_hpp
#define LST_VariableBandpassSecondOrder_hpp

#include "../Source.hpp"
#include "../Buffer.hpp"

/// A variable-cutoff second-order bandpass filter derived from a continuous-time
/// model using the bilinear transform.

// Wasn't designed to have a time-varying cutoff but it seems to be stable.
// Same filter as ButterworthBandpass with a prototype order of 1
// (and an order of 2) but for the time-varying cutoff.

namespace lst
{

class VariableBandpassSecondOrder : public Source
{

public:

    VariableBandpassSecondOrder (Source & input, Source & lowCutoff, Source & highCutoff);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & input;

    Source & lowCutoff;
    Source & highCutoff;

    double fs {0}; // sample rate

    // filter state
    double d1 {0};
    double d2 {0};

    Buffer output;

    std::vector<Source *> children_ {&input, &lowCutoff, &highCutoff};
};

} // end namespace lst

#endif
