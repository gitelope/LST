
#ifndef __LST__AllPass__
#define __LST__AllPass__

#include "Source.hpp"
#include "CombFilter.h"

//Schroeder's 1961 Allpass
//"Colorless" Artificial Reverberation

using SharedAllpass = std::shared_ptr<class AllPass>;

class AllPass : public Source {

public:
    
    AllPass(double delayTime, double gain, SharedSource & inputSignal);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source interface
    
private:

    double gain;

    SharedSource inputSignal;
    CombFilter combFilter;

    //not inititialized in the ctor
    std::vector<double> buffer;
};

#endif /* defined(__LST__AllPass__) */
