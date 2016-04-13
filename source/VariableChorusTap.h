
#ifndef __LST__VariableChorusTap__
#define __LST__VariableChorusTap__

#include "Source.h"
#include <memory>
#include "LookupTable.h"
#include "VariableLookupOscillator.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Add.h"
#include "VariableDelayTap.h"
#include <cassert>

using SharedVariableChorusTap = std::shared_ptr<class VariableChorusTap>;

class VariableChorusTap : public Source{

public:
    VariableChorusTap(SharedSource & baseDelay, SharedSource & depth, SharedSource & modulationRate,
              SharedLookupTable & waveform, SharedMultiTapDelay & multitap);
    
    //Source interface
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source

    void SetBaseDelay(SharedSource & delay);
    void SetDepth(SharedSource & depth);
    void SetFrequency(SharedSource & frequency);
    void Set(SharedSource & delay,
             SharedSource & depth,
             SharedSource & frequency);

    void SetMaximumDelayInSeconds(double seconds);
    std::string serialized();
    
private:
    
    double sampleRate;

    SharedVariableLookupOscillator modulator;
    SharedAdd modulatedTapLengthInSeconds;
    
    SharedMultiTapDelay multiTapDelay;
    SharedVariableDelayTap variableDelayTap;
    
    bool alreadyVisited, prepared;
    
    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__VariableChorusTap__) */

