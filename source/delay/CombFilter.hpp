
#ifndef LST_CombFilter_hpp
#define LST_CombFilter_hpp

#include "../Source.hpp"
#include "../sampling/LookupTable.hpp"

/// A feedback comb filter

// from "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// y[n] = x[n] + g * y[n-d]

namespace lst
{

class CombFilter : public Source
{
public:
    
    CombFilter (double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy);
    
    // Source interface
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:

    void ResetHistory();
    
    double delayTime;
    double delayInSamples {0};
    double feedbackGain;
    Source & inputSignal;
    std::vector<Source *> children_ {&inputSignal};
    LookupTable outputHistory;
    std::size_t writeLocation {0}; //location of write head in samples

    std::vector<double> output;
};

} // namespace lst

#endif
