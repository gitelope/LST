
#include "SampleRateNotifier.h"
#include "SampleRateObserver.h"

void SampleRateNotifier::SetSampleRate(double newSampleRate)
{
    if(sampleRate!=newSampleRate){
        sampleRate=newSampleRate;
        NotifyObservers();
    }
}

void SampleRateNotifier::NotifyObservers()
{
    for(auto & observer : observers)
    {
        if (auto temp = observer.lock()) {
            // Has to be copied into a shared_ptr before usage
            temp->SetSampleRate(sampleRate);
        }
        else {
            //pointer expired
        }
        
    }
}

void SampleRateNotifier::RegisterObserver(std::shared_ptr<SampleRateObserver> & observer){
    observers.push_back(observer);
}