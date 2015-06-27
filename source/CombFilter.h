
#ifndef __LST__CombFilter__
#define __LST__CombFilter__

#include "Source.h"
#include "WritableTable.h"

//Schroeder's 1961 Comb Filter
//"Colorless" Artificial Reverberation

class CombFilter : public Source{
public:
    
    CombFilter(double delayTime, double gain, SharedSource & inputSignal);
    
    //Source interface
    virtual std::vector<double> const & out() override;
    virtual void ResetVisitedStatus() override;
    virtual void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //end Source interface
    
private:
    void ResetHistory();
    void SetSampleRate(double sampleRate);
    void WriteSamples(std::vector<double> const & samples);
    
    double delayTime, gain, sampleRate;
    bool alreadyVisited;
    
    SharedSource soundSource;
    
    //location of write head in samples
    std::size_t writeLocation;
    WritableTable table;
    
    //not inititialized in the ctor
    std::vector<double> output;
    std::vector<double> mix;
};

#endif /* defined(__LST__CombFilter__) */
