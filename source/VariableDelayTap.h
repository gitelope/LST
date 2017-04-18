
#ifndef VariableDelayTap_h
#define VariableDelayTap_h

#include "MultiTapDelay.h"
#include "Source.hpp"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

using SharedVariableDelayTap = std::shared_ptr<class VariableDelayTap>;

class VariableDelayTap : public Source {
    
public:
    VariableDelayTap(SharedMultiTapDelay & multitap,
             SharedSource & tapTime);
    
    double tapTimeInSamples() const;
    
    //Source
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;

private:
    SharedMultiTapDelay multiTapDelay;
    std::vector<double> buffer;
    //would be more efficient to put one output buffer in each MultiTapDelay,
    //but this is multithreading friendly right out of the box
    SharedSource tapTime; //input signal used for variable tap length
    double sampleRate;
};

#endif
