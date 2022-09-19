
#ifndef LST_LowpassFilter_hpp
#define LST_LowpassFilter_hpp

#include "../Source.hpp"
#include <vector>

/// one-pole low-pass filter with input gain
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

    void SetAlpha();

    double sampleRate {0};
    double cutoff {0};
    double alpha {0};
    double gain {0};
    double lastOutputSample {0};

    Source & input;
    std::vector<Source *> children_ {&input};

    std::vector<double> output;
};

} // namespace lst

#endif
