
#ifndef DELAYTAP_H
#define DELAYTAP_H

#include "MultiTapDelay.h"
#include "Source.h"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

using SharedDelayTap = std::shared_ptr<class DelayTap>;

class DelayTap : public Source{

public:
    DelayTap(SharedMultiTapDelay & multitap,
             double tapTime);
    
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
    bool alreadyVisited, prepared;
    double tapTime, sampleRate;
};

#endif
