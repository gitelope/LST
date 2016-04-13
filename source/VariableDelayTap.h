
#ifndef VariableDelayTap_h
#define VariableDelayTap_h

#include "MultiTapDelay.h"
#include "Source.h"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

using SharedVariableDelayTap = std::shared_ptr<class VariableDelayTap>;

class VariableDelayTap : public Source{
    
public:
    VariableDelayTap(SharedMultiTapDelay & multitap,
             SharedSource & tapTime);
    
    double tapTimeInSamples() const;
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    
private:
    SharedMultiTapDelay multiTapDelay;
    std::vector<double> buffer;
    //would be more efficient to put one output buffer in each MultiTapDelay,
    //but this is multithreading friendly right out of the box
    bool alreadyVisited;
    bool prepared;
    SharedSource tapTime; //input signal used for variable tap length
    double sampleRate;
};

#endif
