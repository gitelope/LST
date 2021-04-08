
#ifndef LST_CombFilter_hpp
#define LST_CombFilter_hpp

#include "Source.hpp"
#include "LookupTable.hpp"

/// A feedback comb filter

// from "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// y[n] = x[n] + g * y[n-d]

namespace lst
{

class CombFilter : public Source
{
public:
    
    CombFilter(double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy);
    
    // Source interface
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:

    void ResetHistory();
    
    double delayTime, feedbackGain, sampleRate;
    Source & inputSignal;
    LookupTable outputHistory;
    std::size_t writeLocation; //location of write head in samples

    std::vector<double> output;
};

} // namespace lst

#endif
