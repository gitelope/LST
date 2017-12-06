
#ifndef __LST__CombFilter__
#define __LST__CombFilter__

#include "Source.hpp"
#include "LookupTable.hpp"
#include "Delay.hpp"
#include "Gain.hpp"
#include "Add.hpp"

/// A feedback comb filter

// from "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// y[n] = x[n] + g * y[n-d]

class CombFilter : public Source {
public:
    
    CombFilter(double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source interface
    
private:

    void ResetHistory();
    
    double delayTime, feedbackGain, sampleRate;
    Source & inputSignal;
    LookupTable outputHistory;
    std::size_t writeLocation; //location of write head in samples

    std::vector<double> output;
};

#endif
