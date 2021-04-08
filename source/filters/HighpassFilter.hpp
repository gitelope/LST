
#ifndef LST_HighpassFilter_hpp
#define LST_HighpassFilter_hpp

#include "Source.hpp"

/// a simple IIR high-pass filter with input gain
//  y[i] = α * (y[i-1] + g * (x[i] - x[i-1]))

namespace lst
{

class HighpassFilter : public Source
{
public:
    
	HighpassFilter(double cutoffFrequency, double gain, Source & inputSignal);
	void SetCutoff(double cutoff);

    //Source
    void Render(long long time, size_t uniqueTaskID) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:

    void filter(std::vector<double> const & input);
    void SetSampleRate(double);

    double gain, RC, alpha;
    double lastInputSample, lastOutputSample;

    Source & inputSignal;
    std::vector<double> buffer;
};

} // namespace lst

#endif
