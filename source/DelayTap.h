
#ifndef DELAYTAP_H
#define DELAYTAP_H

#include "MultiTapDelay.h"
#include "Source.h"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

class DelayTap : public Source{

public:
    DelayTap(std::shared_ptr<MultiTapDelay> & multitap,
             double tapTime, std::size_t framesPerBuffer, double sampleRate);
    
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
    double tapTime;
    double sampleRate;
};

#endif
