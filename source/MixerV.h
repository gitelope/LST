
#ifndef __LST__MixerV__
#define __LST__MixerV__

#include "Source.h"
#include <vector>
#include <memory>

using SharedMixerV = std::shared_ptr<class MixerV>;

class MixerV :  public Source{
public:
    
    MixerV();
    void AddSource(SharedSource & source, SharedSource & gain);
    void SetMasterGain(SharedSource & gain);
    //explicit MixerV(SharedSource & masterGain);
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
    void AddToBuffer(std::vector<double> const & v, std::vector<double> const & channelGain, std::vector<double> const & masterGain);
    void ZeroBuffer();

    bool alreadyVisited, prepared;
    double sampleRate;

    SharedSource masterGain;
    std::vector<SharedSource> soundSources;
    std::vector<SharedSource> gains;

    std::vector<double> buffer;
};

#endif /* defined(__LST__MixerV__) */
