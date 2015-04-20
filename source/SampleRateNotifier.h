
#ifndef __LST__SampleRateNotifier__
#define __LST__SampleRateNotifier__

#include <list>
#include <memory>
#include "SampleRateObserver.h"

class SampleRateNotifier{
public:
    void SetSampleRate(double newSampleRate);
    void RegisterObserver(std::shared_ptr<SampleRateObserver> &);
private:
    void NotifyObservers();
    std::list<std::weak_ptr<SampleRateObserver>> observers;
    double sampleRate;
};

#endif
