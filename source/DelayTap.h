
#ifndef DELAYTAP_H
#define DELAYTAP_H

#include "MultiTapDelay.h"
#include "SoundSource.h"
#include <memory>
#include <vector>

/// Returns audio from a MultiTapDelay according to its delay time.

class DelayTap : public SoundSource{

public:
    DelayTap(std::shared_ptr<MultiTapDelay> & multitap,
             double tapTime, int framesPerBuffer, double sampleRate);
    
    double tapTimeInSamples() const;
    
    //SoundSource
    std::vector<double> const & fillBuffer(size_t length);
    void ResetVisitedStatus();
    
private:
    std::shared_ptr<MultiTapDelay> mMultiTapDelay;
    std::vector<double> mBuffer;  
    //would be more efficient to put one output buffer in each MultiTapDelay,
    //but this is multithreading friendly right out of the box
    bool mVisited;
    double mTapTime;
    double mSampleRate;
};

#endif
