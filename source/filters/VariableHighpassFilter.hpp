
#ifndef LST_VariableHighpassFilter_hpp
#define LST_VariableHighpassFilter_hpp

#include "../Source.hpp"

/// y[n] = α[n] * (y[n-1] + g * (x[n] - x[n-1]))

// is this stable with a time-varying cutoff?

namespace lst
{

class VariableHighpassFilter : public Source
{
public:
    
    VariableHighpassFilter (Source & cutoffFrequency,
                            double gain,
                            Source & inputSignal);
    
    //Source
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:
    
    void SetSamplePeriod (double);
    
    double gain;

    double samplePeriod {0};

    double lastInputSample {0};
    double lastOutputSample {0};

    Source & input;
    Source & cutoff;
    std::vector<Source *> children_ {&input, &cutoff};

    std::vector<double> output;
};

} // namespace lst

#endif
