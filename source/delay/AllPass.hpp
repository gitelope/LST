
#ifndef LST_AllPass_hpp
#define LST_AllPass_hpp

#include "../sampling/LookupTable.hpp"
#include "../Source.hpp"

/// An All-pass filter from
// "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// From figure 2, we can derive this system of
// difference equations:

// y[n] = -g x[n] + (1-g^2) a[n-d]
// a[n] =    x[n] +       g a[n-d]
// where a[n] is the nth sample coming from
// the add that is part of the feedback loop
// (comb filter), g is the feedback gain,
// and d is the delay in samples.

// We can solve for y[n] in terms of y and x only:

// y[n] = -g x[n] + x[n-d] + g y[n-d]

namespace lst
{

class AllPass : public Source
{
public:

    AllPass(double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy);
    
    void ResetHistory();

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    double delayTime, feedbackGain;
    double tapLengthInSamples {0};
    Source & inputSignal;
    std::vector<Source *> children_ {&inputSignal};

    LookupTable outputHistory;
    size_t writeLocation {0};

    InterpolationStrategy interpolationStrategy;

    std::vector<double> output;
};

} // namespace lst

#endif
