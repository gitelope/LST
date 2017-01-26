
#ifndef __LST__AllPass__
#define __LST__AllPass__

#include "Source.h"
#include "CombFilter.h"

//Schroeder's 1961 Allpass
//"Colorless" Artificial Reverberation

using SharedAllpass = std::shared_ptr<class AllPass>;

class AllPass : public Source {

public:
    
    AllPass(double delayTime, double gain, SharedSource & inputSignal);
    
    //Source interface
    virtual std::vector<double> out(long long time) override;
    virtual void ResetVisitedStatus() override;
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //end Source interface
    
private:

    void ResetHistory();
    
    double gain, sampleRate;

    long long currentTimeInSamples;
    bool prepared;

    SharedSource inputSignal;
    CombFilter combFilter;
    
    //not inititialized in the ctor
    std::vector<double> buffer;
};

#endif /* defined(__LST__AllPass__) */
