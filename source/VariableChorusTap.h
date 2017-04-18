
#ifndef __LST__VariableChorusTap__
#define __LST__VariableChorusTap__

#include "Source.hpp"
#include <memory>
#include "LookupTable.h"
#include "VariableLookupOscillator.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Add.h"
#include "VariableDelayTap.h"
#include <cassert>

using SharedVariableChorusTap = std::shared_ptr<class VariableChorusTap>;

class VariableChorusTap : public Source {

public:
    VariableChorusTap(SharedSource & baseDelay, SharedSource & depth, SharedSource & modulationRate,
              SharedLookupTable & waveform, SharedMultiTapDelay & multitap);
    
    //Source interface
    void Render( long long time ) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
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

    SharedVariableLookupOscillator modulator;
    SharedAdd modulatedTapLengthInSeconds;

    SharedMultiTapDelay multiTapDelay;
    SharedVariableDelayTap variableDelayTap;

    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__VariableChorusTap__) */

