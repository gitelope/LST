
#ifndef VARIABLELOWPASSFILTER_H
#define VARIABLELOWPASSFILTER_H

#include "Source.hpp"
#include <vector>
#include <memory>

/// y[i] = (α[i]*g) * x[i] + (1-α[i]) * y[i-1]

class VariableLowpassFilter : public Source {

public:

    VariableLowpassFilter(Source * cutoffFrequency, double gain, Source * inputSignal);
    
    /*Source ABC*/
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    /*end Source*/
    
private:

    void filter(std::vector<double> const & input, std::vector<double> const & cutoff);
    void SetSampleRate(double sampleRate);

    double gain, samplePeriod;
    double lastOutputSample;

    Source * inputSignal;
    Source * cutoffFrequency;

    std::vector<double> buffer;
};

#endif
