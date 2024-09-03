
#ifndef LST_HighpassFilter_hpp
#define LST_HighpassFilter_hpp

#include "../Source.hpp"

/// a simple IIR high-pass filter with input gain
//  y[i] = α * (y[i-1] + g * (x[i] - x[i-1]))

namespace lst
{

class HighpassFilter : public Source
{
public:

    HighpassFilter(double cutoffFrequency, double gain, Source & input);

    //Source
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void SetSampleRate(double);

    double gain, RC;
    double alpha {0};
    double lastInputSample {0};
    double lastOutputSample {0};

    Source & input;
    std::vector<Source *> children_ {&input};
    std::vector<double> output;
};

} // namespace lst

#endif
