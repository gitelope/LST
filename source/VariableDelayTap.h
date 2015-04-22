
#ifndef VariableDelayTap_h
#define VariableDelayTap_h

#include "MultiTapDelay.h"
#include "Source.h"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

class VariableDelayTap : public Source{
    
public:
    VariableDelayTap(std::shared_ptr<MultiTapDelay> & multitap,
             SharedSource & tapTime,
             std::size_t framesPerBuffer, double sampleRate);
    
    double tapTimeInSamples() const;
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    
private:
    std::shared_ptr<MultiTapDelay> multiTapDelay;
    std::vector<double> buffer;
    //would be more efficient to put one output buffer in each MultiTapDelay,
    //but this is multithreading friendly right out of the box
    bool alreadyVisited=false;
    SharedSource tapTime; //input signal used for variable tap length
    double sampleRate;
};

#endif
