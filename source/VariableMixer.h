
#ifndef __LST__VariableMixer__
#define __LST__VariableMixer__

#include "Source.h"
#include <vector>
#include <memory>

using SharedVariableMixer = std::shared_ptr<class VariableMixer>;

class VariableMixer :  public Source{
public:
    
    VariableMixer();
    //explicit VariableMixer(SharedSource & masterGain);

    void SetMasterGain(SharedSource & gain);
    void AddSource(SharedSource & source, SharedSource & gain);
    void SetChannelGain(size_t channel, SharedSource & gain);
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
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

#endif /* defined(__LST__VariableMixer__) */
