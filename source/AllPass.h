
#ifndef LST_AllPass_h
#define LST_AllPass_h

#include "Source.hpp"
#include "CombFilter.h"

//Schroeder's 1961 Allpass
//"Colorless" Artificial Reverberation

class AllPass : public Source {

public:
    
    AllPass(double delayTime, double gain, Source * inputSignal);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source interface
    
private:

    double gain;

    Source * inputSignal;
    CombFilter combFilter;

    //not inititialized in the ctor
    std::vector<double> buffer;
};

#endif
