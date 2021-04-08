
#ifndef LST_VariableLowpassFilter_hpp
#define LST_VariableLowpassFilter_hpp

#include "Source.hpp"
#include <vector>

/// y[n] = (α[n]*g) * x[n] + (1-α[n]) * y[n-1]

// is this stable with a time-varying cutoff?

namespace lst
{

class VariableLowpassFilter : public Source
{
public:

    VariableLowpassFilter(Source & cutoffFrequency, double gain, Source & inputSignal);
    
    /*Source ABC*/
    void Render(long long time, size_t uniqueTaskID) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    /*end Source*/
    
private:

    void filter(std::vector<double> const & input, std::vector<double> const & cutoff);
    void SetSampleRate(double sampleRate);

    double gain, samplePeriod;
    double lastOutputSample;

    Source & inputSignal;
    Source & cutoffFrequency;

    std::vector<double> buffer;
};

} // namespace lst

#endif
