
#ifndef LST_VariableLowpassFilter_hpp
#define LST_VariableLowpassFilter_hpp

#include "../Source.hpp"
#include <vector>

/// y[n] = (α[n]*g) * x[n] + (1-α[n]) * y[n-1]

// is this stable with a time-varying cutoff?

namespace lst
{

class VariableLowpassFilter : public Source
{
public:

    VariableLowpassFilter (Source & cutoff, double gain, Source & input);
    
    /*Source ABC*/
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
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

    std::vector<double> output;
};

} // namespace lst

#endif
