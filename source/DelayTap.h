
#ifndef DELAYTAP_H
#define DELAYTAP_H

#include "MultiTapDelay.h"
#include "Source.hpp"

#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

class DelayTap : public Source {

public:
    DelayTap(MultiTapDelay * multitap,
             double tapTime);
    
    double tapTimeInSamples() const;
    
    //Source
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    
private:
    MultiTapDelay * multiTapDelay;
    std::vector<double> buffer;
    double tapTime, sampleRate;
};

#endif
