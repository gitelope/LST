
#ifndef LST_VariableHighpassFilter_hpp
#define LST_VariableHighpassFilter_hpp

#include "Source.hpp"

/// y[n] = α[n] * (y[n-1] + g * (x[n] - x[n-1]))

// is this stable with a time-varying cutoff?

namespace lst
{

class VariableHighpassFilter : public Source
{
public:
    
    VariableHighpassFilter(Source & cutoffFrequency,
                           double gain,
                           Source & inputSignal);
    
    //Source
    void Render(long long time, size_t uniqueTaskID) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:
    
    void filter(std::vector<double> const & input, std::vector<double> const & cutoffFrequency);
    void SetSampleRate(double);
    
    double gain, samplePeriod;

    double lastInputSample, lastOutputSample;

    Source & inputSignal;
    Source & cutoffFrequency;

    std::vector<double> buffer;
};

} // namespace lst

#endif
