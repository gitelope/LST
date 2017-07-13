
#ifndef __LST__CombFilter__
#define __LST__CombFilter__

#include "Source.hpp"
#include "LookupTableNew.hpp"
#include "Delay.h"
#include "Gain.h"
#include "Add.h"

/// A feedback comb filter

// from "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// y[n] = x[n] + g * y[n-d]

class CombFilter : public Source {
public:
    
    CombFilter(double delayTime, double feedbackGain, Source * inputSignal);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source interface
    
    //not implemented yet:
    //void SetDelayTime();
    //void SetGain();
    //void RegisterInput(Source * input);
    
private:

    void ResetHistory();
    
    double delayTime, feedbackGain, sampleRate;
    Source * inputSignal;
    LookupTableNew outputHistory;
    std::size_t writeLocation; //location of write head in samples

    std::vector<double> output;
};

#endif
