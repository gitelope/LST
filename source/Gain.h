
#ifndef __LST__Gain__
#define __LST__Gain__

#include "Source.h"
#include <vector>
#include <memory>

using SharedGain = std::shared_ptr<class Gain>;

class Gain : public Source
{
public:
    
    Gain(double gain);
    Gain(double gain, SharedSource & input);
    
    //Source interface
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void SetGain(double gain);
    void SetInput(SharedSource & inputSignal);

private:
    
    SharedSource input;
    double gain, sampleRate;
    std::vector<double> buffer;
    long long currentTimeInSamples;
    bool prepared;
};

#endif /* defined(__LST__Gain__) */
