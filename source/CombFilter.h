
#ifndef __LST__CombFilter__
#define __LST__CombFilter__

#include "Source.hpp"
#include "WritableTable.h"
#include "Delay.h"
#include "Gain.h"
#include "Add.h"

//Schroeder's 1961 Comb Filter
//"Colorless" Artificial Reverberation

class CombFilter : public Source {
public:
    
    CombFilter(double delayTime, double gain, Source * inputSignal);
    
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
    //not implemented:
    //void ResetHistory();
    
    Delay delay;
    Gain feedbackGain;
    Add add;

    //not inititialized in the ctor
    std::vector<double> output;
    
    double sampleRate;
};

#endif
