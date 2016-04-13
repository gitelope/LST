
#ifndef __LST__ChorusTap__
#define __LST__ChorusTap__

#include "Source.h"
#include <memory>
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Add.h"
#include "VariableDelayTap.h"
#include <cassert>

using SharedChorusTap = std::shared_ptr<class ChorusTap>;

class ChorusTap : public Source{
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency,
              SharedLookupTable & waveform, SharedMultiTapDelay & multitap);
    
    //Source interface
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void Set(double delay, double depth, double frequency);
    void SetDelay(double delay);
    void SetDepth(double depth);
    void SetFrequency(double frequency);
    
    double delay();
    double depth();
    double frequency();
    
    std::string serialized();
private:

    double sampleRate;

    SharedMultiTapDelay multiTapDelay;
    SharedLookupOscillator modulator;
    SharedConstant baseTapLengthInSeconds;
    SharedAdd modulatedTapLengthInSeconds;

    SharedVariableDelayTap variableDelayTap;

    bool alreadyVisited;
    bool prepared;

    std::vector<double> outputBuffer;
};

#endif /* defined(__LST__ChorusTap__) */
