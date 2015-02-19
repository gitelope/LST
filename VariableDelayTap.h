
#ifndef VariableDelayTap_h
#define VariableDelayTap_h

#include "MultiTapDelay.h"
#include "SoundSource.h"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

class VariableDelayTap : public SoundSource{
    
public:
    VariableDelayTap(std::shared_ptr<MultiTapDelay> & multitap,
             std::shared_ptr<SoundSource> & tapTime,
             std::size_t framesPerBuffer, double sampleRate);
    
    double tapTimeInSamples() const;
    
    //SoundSource
    std::vector<double> const & out();
    void ResetVisitedStatus();
    
private:
    std::shared_ptr<MultiTapDelay> multiTapDelay;
    std::vector<double> buffer;
    //would be more efficient to put one output buffer in each MultiTapDelay,
    //but this is multithreading friendly right out of the box
    bool alreadyVisited=false;
    std::shared_ptr<SoundSource> tapTime;
    double sampleRate;
};

#endif
