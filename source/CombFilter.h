
#ifndef __LST__CombFilter__
#define __LST__CombFilter__

#include "Source.h"
#include "WritableTable.h"
#include "Delay.h"
#include "Gain.h"
#include "Add.h"

//Schroeder's 1961 Comb Filter
//"Colorless" Artificial Reverberation

class CombFilter : public Source{
public:
    
    CombFilter(double delayTime, double gain, SharedSource & inputSignal);
    
    //Source interface
    virtual std::vector<double> const & out(unsigned long long int time) override;
    virtual void ResetVisitedStatus() override;
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //end Source interface
    
    //not implemented yet:
    //void SetDelayTime();
    //void SetGain();
    //void RegisterInput(SharedSource & input);
    
private:
    //not implemented:
    //void ResetHistory();
    
    SharedDelay delay;
    SharedGain feedbackGain;
    SharedAdd add;
    bool alreadyVisited, prepared;
    //not inititialized in the ctor
    std::vector<double> output;
    
    double sampleRate;
};

#endif /* defined(__LST__CombFilter__) */
