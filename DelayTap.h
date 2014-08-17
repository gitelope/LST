
#ifndef DELAYTAP_H
#define DELAYTAP_H

#include "MultitapDelay.h"
#include "SoundSource.h"

class DelayTap : public SoundSource{
public:
    
    DelayTap(MultitapDelay * multitap, double tapTime, int framesPerBuffer, double sampleRate);
    double tapTimeInSamples() const;
    
    //SoundSource
    std::vector<double> const & fillBuffer(int length);
    void ResetVisitedStatus();
    
private:
    //int mTapSize;
    MultitapDelay * mMultitapDelay; 
    std::vector<double> mBuffer;  
    //would be more efficient to put one output buffer in each MultitapDelay,
    //but this is multithreading friendly right out of the box
    bool mVisited;
    double mTapTime;
    double mSampleRate;
};

#endif
