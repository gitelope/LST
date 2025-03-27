
#ifndef LST_VariableLowpassFilterCorrected_hpp
#define LST_VariableLowpassFilterCorrected_hpp

#include "../Source.hpp"
#include <vector>

/// y[n] = (α[n]*g) * x[n] + (1-α[n]) * y[n-1]

// is this stable with a time-varying cutoff?

namespace lst
{

class VariableLowpassFilterCorrected : public Source
{
public:

    VariableLowpassFilterCorrected (Source & cutoff, double gain, Source & input);

    /*Source ABC*/
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    /*end Source*/

private:

    void SetSamplePeriod (double sampleRate);

    double gain;
    double samplePeriod {0};
    double lastOutputSample {0};

    Source & input;
    Source & cutoff;

    std::vector<Source *> children_ { &input, &cutoff };

    Buffer output;
};

} // namespace lst

#endif
