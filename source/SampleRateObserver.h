
#ifndef __LST__SampleRateObserver__
#define __LST__SampleRateObserver__

class SampleRateNotifier;

class SampleRateObserver{
public:
    virtual void SetSampleRate(double sampleRate)=0;
    //virtual void RegisterWithSampleRateNotifier(SampleRateNotifier & sampleRateNotifier)=0;
    virtual ~SampleRateObserver()=0;
};

#endif
