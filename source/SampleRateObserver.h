
#ifndef __LST__SampleRateObserver__
#define __LST__SampleRateObserver__

class SampleRateObserver{
public:
    virtual void SetSampleRate(double newSampleRate)=0;
    virtual ~SampleRateObserver()=0;
};

#endif
