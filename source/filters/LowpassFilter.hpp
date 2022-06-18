
#ifndef LST_LowpassFilter_hpp
#define LST_LowpassFilter_hpp

#include "../Source.hpp"
#include <vector>

/// simple IIR low-pass filter with input gain
//  y[i] = (α * g) * x[i] + (1-α) * y[i-1]

namespace lst
{

class LowpassFilter : public Source
{
public:
    
	LowpassFilter (double cutoff, double gain, Source & input);
    void SetCutoff (double cutoff);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:

    void SetAlpha (double sampleRate);

    double sampleRate {0};
    double cutoff, alpha, gain;
    double lastOutputSample {0};

    Source & input;
    std::vector<Source *> children_ {&input};

    std::vector<double> output;
};

} // namespace lst

#endif
