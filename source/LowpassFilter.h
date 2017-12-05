
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "Source.hpp"
#include <vector>
#include <memory>

/// simple IIR low-pass filter with input gain
//  y[i] = (α * g) * x[i] + (1-α) * y[i-1]

class LowpassFilter : public Source{

public:
    
	LowpassFilter(double cutoffFrequency, double gain, Source & inputSignal);
    void SetCutoff(double cutoff);

    /*Source ABC*/
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    /*end Source*/
    
private:

    void SetAlpha();

    void filter(std::vector<double> const & input);

    double cutoff, sampleRate, alpha, gain;
    double lastOutputSample;

    Source & inputSignal;

    std::vector<double> buffer;
};

#endif
